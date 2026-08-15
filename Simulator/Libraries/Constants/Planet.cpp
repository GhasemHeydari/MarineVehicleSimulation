#include "Planet.h"

Planet::Planet(double radius, double standardGravitational, double rateAroundItself, Vector zonalHarmonics)
{
    this->radius    = radius;
    this->mu        = standardGravitational;
    this->omega     = rateAroundItself;
    this->J2        = zonalHarmonics(0);
    this->J3        = zonalHarmonics(1);
    this->J4        = zonalHarmonics(2);
    this->J5        = zonalHarmonics(3);
    this->J6        = zonalHarmonics(4);

}
