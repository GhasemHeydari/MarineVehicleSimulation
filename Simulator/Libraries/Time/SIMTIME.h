#ifndef SIMTIME_H
#define SIMTIME_H

#include "DateTime.h"
#include "JulianDate.h"


class SimTime {
public:
    SimTime(double dt, double tf, DateTime* initialDateTime);

    bool finished();
    void advance();
    void SetTime(double t);
    void SetDateTime();
    double getTime() const;
    double getStepsize() const;
    bool isReal() const;
    void setReal(bool value);
    double elapsedSteps();
    void Reset(double jd);
    static SimTime* create(double dt, double finishTime, DateTime* dateTime);

    JulianDate* jd;
    DateTime* DateTimeOfSimulation;
    DateTime* InitialDateTime;
    double t;
    double dt;
    double tf;
    bool _isReal;
    bool stop;
    double cnt;
    double jd0;
    int year;
    int month;
    int day;
    int hour;
    int min;
    double sec;
    double millisec;
};

#endif /* SIMTIME_H */
