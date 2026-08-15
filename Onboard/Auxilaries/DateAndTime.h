#ifndef DATEANDTIME_H
#define DATEANDTIME_H

#include "ConstantsAndMathematics.h"

void ConvertDayOfYearToDateTime(uint16_t year, double dayOfYearWithFraction, uint16_t dateTime[6], FP *fractionOfSecond);
void ConvertJulianDateToDateTime(double julianDate, uint16_t dateTime[6], FP *fractionOfSecond);
double ConvertDateTimeToJulianDate(const uint16_t dateTime[6], FP fractionOfSecond);
double ConvertDateTimeToModifiedJulianDate(const uint16_t dateTime[6], FP fractionOfSecond);
double ConvertJulianDateToModifiedJulianDate(double julianDate);
#endif // DATEANDTIME_H
