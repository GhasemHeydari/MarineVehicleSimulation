#include "DateAndTime.h"

void ConvertDayOfYearToDateTime(uint16_t year, double dayOfYearWithFraction, uint16_t dateTime[6], FP *fractionOfSecond)//Note : dayofYear is : day of year + hour from 00:00 UT
{
    uint16_t dayOfYearLUT[13];
    bool flagLeapYear = ((year % 4) == 0);
    dayOfYearLUT[0]   = 0;
    dayOfYearLUT[1]   = 31;
    dayOfYearLUT[2]   = 59  + flagLeapYear;
    dayOfYearLUT[3]   = 90  + flagLeapYear;
    dayOfYearLUT[4]   = 120 + flagLeapYear;
    dayOfYearLUT[5]   = 151 + flagLeapYear;
    dayOfYearLUT[6]   = 181 + flagLeapYear;
    dayOfYearLUT[7]   = 212 + flagLeapYear;
    dayOfYearLUT[8]   = 243 + flagLeapYear;
    dayOfYearLUT[9]   = 273 + flagLeapYear;
    dayOfYearLUT[10]  = 304 + flagLeapYear;
    dayOfYearLUT[11]  = 334 + flagLeapYear;
    dayOfYearLUT[12]  = 365 + flagLeapYear;

    dateTime[0] = year;

    dateTime[1] = 1;
    while (floor(dayOfYearWithFraction / dayOfYearLUT[dateTime[1]]) != 0){
        dateTime[1] += 1;
    }

    dateTime[2] = (uint16_t)floor(dayOfYearWithFraction) - dayOfYearLUT[dateTime[1]-1];

    double dayFraction = dayOfYearWithFraction - floor(dayOfYearWithFraction);
    double hours; double minutes; double seconds;
    hours             = dayFraction * HOURSPERDAY;
    minutes           = (hours - floor(hours)) * MINUTESPERHOUR;
    seconds           = (minutes - floor(minutes)) * SECONDSPERMINUTE;
    *fractionOfSecond = seconds - floor(seconds);
    dateTime[3]       = floor(hours);
    dateTime[4]       = floor(minutes);
    dateTime[5]       = floor(seconds);
}

double ConvertDateTimeToJulianDate(const uint16_t dateTime[6], FP fractionOfSecond)
{
    double year; double month; double day; double hour; double minute; double second;
    double a; double y; double m;
    double julianDate;

    year    = (double)dateTime[0];
    month   = (double)dateTime[1];
    day     = (double)dateTime[2];
    hour    = (double)dateTime[3];
    minute  = (double)dateTime[4];
    second  = (double)dateTime[5] + (double)fractionOfSecond;

    a = floor((14 - month) / 12);
    y = year + 4800 - a;
    m = month + (12 * a) - 3;

    julianDate = day + floor((153*m + 2)/5) + 365*y + floor(y/4.0) - floor(y/100.0) +
                 floor(y/400.0) - 32045 + (hour - 12)/24 + minute/1440.0 + second/86400.0;

    return julianDate;
}

void ConvertJulianDateToDateTime(double julianDate, uint16_t dateTime[6], FP *fractionOfSecond)
{
    double epoch1900; double year; double leapYears; double month; double dayOfYearWithFraction; double day; double dayFraction; double dayOfYear;
    double hours; double hourFraction; double minutes; double minuteFraction; double seconds; double inttemp;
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
    uint8_t i = 0;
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
    *fractionOfSecond = seconds - floor(seconds);

    dateTime[0] = (uint16_t)year;
    dateTime[1] = (uint16_t)month;
    dateTime[2] = (uint16_t)day;
    dateTime[3] = (uint16_t)floor(hours);
    dateTime[4] = (uint16_t)floor(minutes);
    dateTime[5] = (uint16_t)floor(seconds);
}

double ConvertDateTimeToModifiedJulianDate(const uint16_t dateTime[6], FP fractionOfSecond)
{
    // Calculate modified Julian date.
    // A modified Julian date is the number of days
    // and fractional days since November 17, 1858 00:00:00 (UTC).  Modified
    // Julian dates begin at midnight rather than noon and have the first two
    // digits of the corresponding Julian date removed.

    double jdNow    = 0;
    double jd1858   = 2400000.5;
    jdNow           = ConvertDateTimeToJulianDate(dateTime, fractionOfSecond);

    return (jdNow - jd1858);
}

double ConvertJulianDateToModifiedJulianDate(double julianDate)
{
    // Calculate modified Julian date.
    // A modified Julian date is the number of days
    // and fractional days since November 17, 1858 00:00:00 (UTC).  Modified
    // Julian dates begin at midnight rather than noon and have the first two
    // digits of the corresponding Julian date removed.

    double jd1858   = 2400000.5;

    return (julianDate - jd1858);
}
