#ifndef PLANET_H
#define PLANET_H

#include"../../Libraries/Algebra/Vector.h"

class Planet
{
public:
    Planet(double radius, double standardGravitational, double rateAroundItself, Vector zonalHarmonics);

public:
    double radius;
    double mu;
    double omega;
    double J2;
    double J3;
    double J4;
    double J5;
    double J6;
};

#endif // PLANET_H
