/*
 * DateTime.cpp
 *
 *  Created on: Sep 20, 2018
 *      Author: GhasemHyd
 */

#include "DateTime.h"

DateTime::DateTime(int year, int month, int day, int hour, int minute, double second, double Millisecond) {

    Year        = year;
    Month       = month;
    Day         = day;
    Hour        = hour;
    Min         = minute;
    Sec         = second;
    Millisec    = Millisecond;
}
