#ifndef SERIALPORT_H
#define SERIALPORT_H

#include <QByteArray>
#include <QtSerialPort/QSerialPort>
#include <QList>
#include <QtSerialPort/QSerialPortInfo>
#include <stdint.h>
#include <QDebug>


class SerialPort
{
public:
    SerialPort(QString port, int numberOfReceiveByte, int numberOfSendByte);
    ~SerialPort();
    QByteArray  receiveGate();
    uint  receiveGate(uint8_t* data);
    char receiveChar();
    void sendGate(QByteArray array);
    void sendPackets(QByteArray packet);
    void sendChar(const char *data);
    void EndianChange(uint8_t* Input, uint8_t* Output, uint8_t size);
    QSerialPort *serial;
private:
    QByteArray getPacket;
    int numberReceiveByte;
    int numberSendByte;
    int LoopCtr;
public:
    double* dataRecive;
    char Header[2];
    char array[8];

    const QByteArray &getGetPacket() const;
};

#endif // SERIALPORT_H
