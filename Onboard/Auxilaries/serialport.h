#ifndef SERIALPORT_H
#define SERIALPORT_H

#include <stdio.h>
#include <stdint.h>
#include <windows.h>


void serialPort();
void print_error(const char * context);

// Opens the specified serial port, configures its timeouts, and sets its
// baud rate.  Returns a handle on success, or INVALID_HANDLE_VALUE on failure.
HANDLE open_serial_port(const char * device, uint32_t baud_rate, uint8_t ByteSize, uint8_t Parity, uint8_t StopBits);

// Writes bytes to the serial port, returning 0 on success and -1 on failure.
int write_port(HANDLE port, char *buffer, size_t size);

// Reads bytes from the serial port.
// Returns after all the desired bytes have been read, or if there is a
// timeout or other error.
// Returns the number of bytes successfully read into the buffer, or -1 if
// there was an error reading.
SSIZE_T read_port(HANDLE port, char *buffer, size_t size);

// Sets the target, returning 0 on success and -1 on failure.
// For more information about what this command does, see the "Set Target"
// command in the "Command reference" section of the Jrk G2 user's guide.
int jrk_set_target(HANDLE port, uint16_t target);

// Gets one or more variables from the Jrk (without clearing them).
// Returns 0 for success, -1 for failure.
int jrk_get_variable(HANDLE port, uint8_t offset, uint8_t* buffer, uint8_t length);

// Gets the Target variable from the jrk or returns -1 on failure.
int jrk_get_target(HANDLE port);

// Gets the Feedback variable from the jrk or returns -1 on failure.
int jrk_get_feedback(HANDLE port);


#endif // SERIALPORT_H
