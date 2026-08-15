/*
 * JulianDate.h
 *
 *  Created on: Sep 20, 2018
 *      Author: GhasemHyd
 */

#ifndef JULIANDATE_H_
#define JULIANDATE_H_
#include "DateTime.h"
class DateTime;
class JulianDate {
public:
	JulianDate(DateTime *dt);
    JulianDate(double jd);
	double Output();
	double getJulian() const;
    double setJulian() const;
    DateTime getDate(double julianDate);
public:
	double j;
	double d, a , y, m;
	double Value;
};

#endif /* JULIANDATE_H_ */
