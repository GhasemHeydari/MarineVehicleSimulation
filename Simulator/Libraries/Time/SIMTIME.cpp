#include "SIMTIME.h"
#include "math.h"

SimTime::SimTime(double dt, double tf, DateTime* initialDateTime) {
    t           = 0;
    this->dt    = dt;
    this->tf    = tf;
    _isReal     = true;
    stop        = false;
    cnt         = 0;
    this->jd    = new JulianDate(initialDateTime);
    this->jd0   = (this->jd)->getJulian();
    year        = initialDateTime->Year;
    month       = initialDateTime->Month;
    day         = initialDateTime->Day;
    hour        = initialDateTime->Hour;
    min         = initialDateTime->Min;
    sec         = initialDateTime->Sec;
    millisec    =  initialDateTime->Millisec;

    InitialDateTime = new DateTime(year, month, day, hour, min, sec, millisec);
    this->DateTimeOfSimulation = initialDateTime;
}
SimTime* SimTime::create(double dt, double finishTime, DateTime* dateTime){
	return new SimTime(dt,finishTime,dateTime);
}

bool SimTime::finished() {
    return (bool)(stop || t >= tf);
}

void SimTime::advance() {
    cnt++;
    t = cnt * dt;
    this->sec += dt;
    SetTime(this->sec);
//    (this->DateTimeOfSimulation->Sec) += dt;
//    SetDateTime();
//    this->jd = new JulianDate(this->DateTimeOfSimulation);
}

void SimTime::SetTime(double t){

    this->DateTimeOfSimulation->Sec = (InitialDateTime->Sec) + t;
//    (this->DateTimeOfSimulation->Sec) += dt;
    if(this->DateTimeOfSimulation->Sec >= 60){
        this->DateTimeOfSimulation->Min++;
        this->DateTimeOfSimulation->Sec = 0;
        this->sec = 0;
        if(this->DateTimeOfSimulation->Min >= 60){
            this->DateTimeOfSimulation->Hour++;
            this->DateTimeOfSimulation->Min = 0;
            if(this->DateTimeOfSimulation->Hour >= 24){
                this->DateTimeOfSimulation->Day++;
                this->DateTimeOfSimulation->Hour = 0;
                {
                    if(this->DateTimeOfSimulation->Month == 4 || this->DateTimeOfSimulation->Month == 6 ||
                       this->DateTimeOfSimulation->Month == 9 || this->DateTimeOfSimulation->Month == 11){
                        if(this->DateTimeOfSimulation->Day > 30){
                            this->DateTimeOfSimulation->Month++;
                            this->DateTimeOfSimulation->Day = 1;
                        }

                    }else if(this->DateTimeOfSimulation->Month == 2){
                        if(this->DateTimeOfSimulation->Day > 29){
                            this->DateTimeOfSimulation->Month++;
                            this->DateTimeOfSimulation->Day = 1;
                        }

                    }else{
                        if(this->DateTimeOfSimulation->Day > 31){
                            this->DateTimeOfSimulation->Month++;
                            this->DateTimeOfSimulation->Day = 1;
                        }
                    }
                }
                if(this->DateTimeOfSimulation->Month > 12){
                    this->DateTimeOfSimulation->Year++;
                    this->DateTimeOfSimulation->Month = 1;
                }
            }
        }
    }

    this->jd = new JulianDate(this->DateTimeOfSimulation);
}

void SimTime::SetDateTime()
{
    if(this->DateTimeOfSimulation->Sec >= 60){
        this->DateTimeOfSimulation->Min++;
        this->DateTimeOfSimulation->Sec = 0;
        if(this->DateTimeOfSimulation->Min >= 60){
            this->DateTimeOfSimulation->Hour++;
            this->DateTimeOfSimulation->Min = 0;
            if(this->DateTimeOfSimulation->Hour >= 24){
                this->DateTimeOfSimulation->Day++;
                this->DateTimeOfSimulation->Hour = 0;
                {
                    if(this->DateTimeOfSimulation->Month == 4 || this->DateTimeOfSimulation->Month == 6 ||
                       this->DateTimeOfSimulation->Month == 9 || this->DateTimeOfSimulation->Month == 11){
                        if(this->DateTimeOfSimulation->Day > 30){
                            this->DateTimeOfSimulation->Month++;
                            this->DateTimeOfSimulation->Day = 1;
                        }

                    }else if(this->DateTimeOfSimulation->Month == 2){
                        if(this->DateTimeOfSimulation->Day > 29){
                            this->DateTimeOfSimulation->Month++;
                            this->DateTimeOfSimulation->Day = 1;
                        }

                    }else{
                        if(this->DateTimeOfSimulation->Day > 31){
                            this->DateTimeOfSimulation->Month++;
                            this->DateTimeOfSimulation->Day = 1;
                        }
                    }
                }
                if(this->DateTimeOfSimulation->Month > 12){
                    this->DateTimeOfSimulation->Year++;
                    this->DateTimeOfSimulation->Month = 1;
                }
            }
        }
    }
}

void SimTime::Reset(double jd){

    this->t = (jd - this->jd0) * 86400.0;
    this->jd = new JulianDate(jd);
    (this->DateTimeOfSimulation)->Sec = (InitialDateTime->Sec) + (int)round(t);
    this->t = (DateTimeOfSimulation->Sec) - (InitialDateTime->Sec);
    this->cnt = (int)round(t / this->dt);
}

double SimTime::getStepsize() const{
    return dt;
}

double SimTime::getTime() const{
    return t;
}

bool SimTime::isReal() const {
    return _isReal;
}

void SimTime::setReal(bool value) {
    _isReal = value;
}

double SimTime::elapsedSteps(){
    return cnt;
}
