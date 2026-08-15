/*
 * DateTime.h
 *
 *  Created on: Sep 20, 2018
 *      Author: GhasemHyd
 */

#ifndef DATETIME_H_
#define DATETIME_H_

class DateTime {
public:
    DateTime(int year, int month, int day, int hour, int minute, double second, double Milisec);

public:
	int Year;
	int Month;
	int Day;
	int Hour;
	int Min;
    double Sec;
    double Millisec;
};

#endif /* DATETIME_H_ */
