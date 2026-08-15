/*
 * JulianDate.cpp
 *
 *  Created on: Sep 20, 2018
 *      Author: GhasemHyd
 */

#include "JulianDate.h"
#include <math.h>
JulianDate::JulianDate(DateTime *dt) {

	d = dt->Day;
    a = floor((double)(14 - (dt->Month)) / 12);
	y = (dt->Year) + 4800 - a;
	m = (dt->Month) + (12*a) - 3;

    Value = d + floor((153*m + 2)/5) + 365*y + floor(y/4.0) - floor(y/100.0) +
			floor(y/400.0) - 32045 + (double)((dt->Hour)-12)/24 + (dt->Min)/1440.0 +
            (dt->Sec)/86400.0 + (dt->Millisec) / 86400000.0;
}
JulianDate::JulianDate(double jd){
    this->Value = jd;
}
double JulianDate::Output(){
	return Value;
}
double JulianDate::getJulian() const{
    return Value;
}
double JulianDate::setJulian() const{

    return 0.0;
}

DateTime JulianDate::getDate(double julianDate)
{

    double epoch1900; double year; double leapYears; double month; double dayOfYearWithFraction;
    double day; double dayFraction; double dayOfYear;
    double hours; double hourFraction; double minutes; double minuteFraction; double seconds;
    double inttemp; double fractionOfSecond;
    double lMonth[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    epoch1900             = floor((julianDate - 2415019.5) / 365.25);
    year                  = 1900 + epoch1900;
    leapYears             = floor((year - 1901) / 4);
    dayOfYearWithFraction = (julianDate - 2415019.5) - ((year - 1900) * 365 + leapYears);

    if (dayOfYearWithFraction < 1){
        year                 -= 1;
        leapYears             = floor((year - 1901 ) / 4);
        dayOfYearWithFraction = (julianDate - 2415019.5) - ((year - 1900) * 365 + leapYears );
    }

    if (fmod(year, 4) == 0) {
        lMonth[1] = 29; }

    dayOfYear = floor(dayOfYearWithFraction);
    int i = 0;
    inttemp   = 0;
    while (( dayOfYear > inttemp + lMonth[i] ) & ( i < 11 ))
    {
        inttemp += lMonth[i];
        i++;
    }
    month       = i + 1;
    day         = dayOfYear - inttemp;
    dayFraction = fmod(dayOfYearWithFraction, 1);

    hours             = dayFraction * 24;
    hourFraction      = fmod(hours, 1);
    minutes           = hourFraction * 60;
    minuteFraction    = fmod(hourFraction * 60, 1);
    seconds           = minuteFraction * 60;
    fractionOfSecond  = seconds - floor(seconds);

    DateTime dt = DateTime(year, month, day, hours, minutes, seconds, fractionOfSecond);
    return dt;
}


