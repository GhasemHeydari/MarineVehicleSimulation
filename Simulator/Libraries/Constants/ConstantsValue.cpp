#include "ConstantsValue.h"


ConstantsValue::ConstantsValue()
{
     zonalHarmonic = Vector(5);
     // Earth
     zonalHarmonic(0) = 1.08262668e-3;
     zonalHarmonic(1) = -2.5323e-6;
     zonalHarmonic(2) = -1.6204e-6;
     earth   = new Planet(6.378137019924612e+06, 3.986004415e14,7.2921158546819492e-5,zonalHarmonic);
     // Moon
     zonalHarmonic.clear();
     zonalHarmonic(0) = 2.027e-4;
     moon    = new Planet(1737400, 4.9048695e12, 0, zonalHarmonic);
     // Sun
     zonalHarmonic.clear();
     sun     = new Planet(6.957e+8, 1.32712440018e20, 0, zonalHarmonic);
}

