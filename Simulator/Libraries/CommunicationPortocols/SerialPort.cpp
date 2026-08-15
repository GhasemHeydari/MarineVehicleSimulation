#include "SerialPort.h"

SerialPort::SerialPort(QString port, int numberOfReceiveByte, int numberOfSendByte)
{
    this->numberReceiveByte = numberOfReceiveByte;
    this->numberSendByte    = numberOfSendByte;
    serial = new QSerialPort();
    serial->setPortName((QString)port);
    serial->setBaudRate(QSerialPort::Baud115200);
    serial->setStopBits(QSerialPort::OneStop);
    serial->setParity(QSerialPort::NoParity);
    serial->setFlowControl(QSerialPort::NoFlowControl);
#ifdef ConsoleVersion
    if(serial != nullptr && serial->open(QIODevice::ReadWrite)){
        qDebug() << "Server connected.";
    }else{
        qDebug() << "Server doesn't connect.";
    }
#endif

}

QByteArray SerialPort::receiveGate()
{
    getPacket.clear();
    serial->waitForReadyRead(-1);
    getPacket = serial->readAll();

    return getPacket;
}
uint  SerialPort::receiveGate(uint8_t* data)
{
    getPacket.clear();
    serial->waitForReadyRead(-1);
    getPacket = serial->readAll();
    memcpy(data,getPacket.data(),getPacket.size());
    return getPacket.size();
}
char SerialPort::receiveChar(){
    serial->waitForReadyRead(-1);
    QByteArray receiveData = serial->read(1);
    char* data = receiveData.data();

    return *data;
}

void SerialPort::sendGate(QByteArray array)
{
    QByteArray sendPacket;
    sendPacket.clear();
    sendPacket.append(array);
    sendPackets(sendPacket);
}

void SerialPort::sendPackets(QByteArray packet)
{
    serial->write(packet);
}

void SerialPort::sendChar(const char * data)
{
    serial->write(data);
    serial->waitForBytesWritten(-1); // Data sent
}

void SerialPort::EndianChange(uint8_t* Input, uint8_t* Output, uint8_t size){

    for(uint8_t i = 0; i < size; i++){
        Output[i] = Input[size-i-1];
    }
}

const QByteArray &SerialPort::getGetPacket() const
{
    return getPacket;
}

SerialPort::~SerialPort()
{
    serial->close();
}
