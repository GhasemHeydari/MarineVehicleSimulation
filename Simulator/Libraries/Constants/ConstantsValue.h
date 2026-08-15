#ifndef CONSTANTSVALUE_H
#define CONSTANTSVALUE_H

#include "../../Libraries/Algebra/Vector.h"
#include "../../Libraries/Constants/Planet.h"

const double Pi = 3.141592653589793;
const double E  = 2.7182818284590452354;
const double DEG_TO_RAD = Pi / 180;
const double RAD_TO_DEG = 180 / Pi;
const double PiOver2 = Pi / 2;
const double PiOver3 = Pi / 3;
const double PiOver4 = Pi / 4;
const double PiOver6 = Pi / 6;
const double PiOver180 = Pi / 180;
const double PiOver90 = Pi / 90;
const double TwoPi = 2 * Pi;
const double OneOver2 = 1.0 / 2;
const double OneOver3 = 1.0 / 3;
const double OneOver6 = 1.0 / 6;
const double ThreeOver4 = 3.0 / 4;

const double RPM2RPS = Pi/30;       // RPM to rad/sec
const double RPS2RPM = 30/Pi;       // rad/sec to RPM
const double nanoTesla2Tesla = 1e-9;

class ConstantsValue
{

public:
    ConstantsValue();

public:
    double radius;
    double standardGravitational;
    double rateAroundItself;
    Vector zonalHarmonic;
    Planet *earth;
    Planet *moon;
    Planet *sun;
};

#endif // CONSTANTSVALUE_H
