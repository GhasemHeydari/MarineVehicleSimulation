#include "serialport.h"

void serialPort()
{

};

void print_error(const char * context)
{
  DWORD error_code = GetLastError();
  char buffer[256];
  DWORD size = FormatMessageA(
    FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_MAX_WIDTH_MASK,
    NULL, error_code, MAKELANGID(LANG_ENGLISH, SUBLANG_ENGLISH_US),
    buffer, sizeof(buffer), NULL);
  if (size == 0) { buffer[0] = 0; }
  fprintf(stderr, "%s: %s\n", context, buffer);
}

HANDLE open_serial_port(const char * device, uint32_t baud_rate, uint8_t ByteSize, uint8_t Parity, uint8_t StopBits )
{
  HANDLE port = CreateFileA(device, GENERIC_READ | GENERIC_WRITE, 0, NULL,
    OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
  if (port == INVALID_HANDLE_VALUE)
  {
    print_error(device);
    printf("Invalid handle value in opening serial port.");
    return INVALID_HANDLE_VALUE;
  }

  // Flush away any bytes previously read or written.
  BOOL success = FlushFileBuffers(port);
  if (!success)
  {
    print_error("Failed to flush serial port. \n");
    CloseHandle(port);
    printf("Invalid handle value in opening serial port.");
    return INVALID_HANDLE_VALUE;
  }

  // Configure read and write operations to time out after 100 ms.
  COMMTIMEOUTS timeouts                 = {0};
  timeouts.ReadIntervalTimeout          = 50;
  timeouts.ReadTotalTimeoutConstant     = 1000;
  timeouts.ReadTotalTimeoutMultiplier   = 50;
  timeouts.WriteTotalTimeoutConstant    = 1000;
  timeouts.WriteTotalTimeoutMultiplier  = 50;

  success = SetCommTimeouts(port, &timeouts);
  if (!success)
  {
    print_error("Failed to set serial timeouts. \n");
    CloseHandle(port);
    printf("Invalid handle value in opening serial port.");
    return INVALID_HANDLE_VALUE;
  }

  // Set the baud rate and other options.
  DCB state         = {0};
  state.DCBlength   = sizeof(DCB);
  state.BaudRate    = baud_rate;
  state.ByteSize    = ByteSize; //8;
  state.Parity      = Parity;   //NOPARITY;
  state.StopBits    = StopBits; //ONESTOPBIT;
  success           = SetCommState(port, &state);
  if (!success)
  {
    print_error("Failed to set serial settings. \n");
    CloseHandle(port);
    printf("Invalid handle value in opening serial port.");
    return INVALID_HANDLE_VALUE;
  }else{
      printf("Client connected. \n");
  }

  return port;
}

int write_port(HANDLE port, char * buffer, size_t size)
{
  DWORD written;
  BOOL success = WriteFile(port, buffer, size, &written, NULL);
  if (!success)
  {
    print_error("Failed to write to port. \n");
    return -1;
  }
  if (written != size)
  {
    print_error("Failed to write all bytes to port. \n");
    return -1;
  }
  return 0;
}

SSIZE_T read_port(HANDLE port, char * buffer, size_t size)
{
  DWORD received;
  OVERLAPPED oEventHandler;
  WaitCommEvent(port, &received, &oEventHandler);
  BOOL success = ReadFile(port, buffer, size, &received, NULL);
  if (!success)
  {
    print_error("Failed to read from port");
    return -1;
  }
  return received;
}

int jrk_set_target(HANDLE port, uint16_t target)
{
  if (target > 4095) { target = 4095; }
  uint8_t command[2];
  command[0] = 0xC0 + (target & 0x1F);
  command[1] = (target >> 5) & 0x7F;
  return write_port(port, command, sizeof(command));
}

int jrk_get_variable(HANDLE port, uint8_t offset, uint8_t * buffer, uint8_t length)
{
  uint8_t command[] = { 0xE5, offset, length };
  int result = write_port(port, command, sizeof(command));
  if (result) { return -1; }
  SSIZE_T received = read_port(port, buffer, length);
  if (received < 0) { return -1; }
  if (received != length)
  {
    fprintf(stderr, "read timeout: expected %u bytes, got %lld\n",
      length, (int64_t)received);
    return -1;
  }
  return 0;
}

int jrk_get_target(HANDLE port)
{
  uint8_t buffer[2];
  int result = jrk_get_variable(port, 0x02, buffer, sizeof(buffer));
  if (result) { return -1; }
  return buffer[0] + 256 * buffer[1];
}

int jrk_get_feedback(HANDLE port)
{
  // 0x04 is the offset of the feedback variable in the "Variable reference"
  // section of the Jrk user's guide.  The variable is two bytes long.
  uint8_t buffer[2];
  int result = jrk_get_variable(port, 0x04, buffer, sizeof(buffer));
  if (result) { return -1; }
  return buffer[0] + 256 * buffer[1];
}
