#ifndef IOUTPUTABLE_H
#define IOUTPUTABLE_H
#include "../Time/SIMTIME.h"
class SimTime;

class IOutputable
{
public:
    virtual ~IOutputable() {}
    virtual void output(SimTime& st) = 0;
};

#endif // IOUTPUTABLE_H
