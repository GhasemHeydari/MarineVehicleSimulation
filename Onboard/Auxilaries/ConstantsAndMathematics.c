#include "ConstantsAndMathematics.h"

FP Sign(FP x)
{
    FP sgnx;

    if(x < 0) {
        sgnx = -1.0;

    } else if(x == 0) {
        sgnx = 0.0;

    } else {
        sgnx = +1.0; }

    return sgnx;
}

FP Sin(FP x)
{
    FP sinx;

    if (sizeof(x) == sizeOfFloat) { // Float
        sinx = (FP)sinf(x);
    } else if (sizeof(x) == sizeOfDouble) { // Double
        sinx = (FP)sin(x);
    }

    return sinx;
}

FP Cos(FP x)
{
    FP cosx;

    if (sizeof(x) == sizeOfFloat) { // Float
        cosx = (FP)cosf(x);
    } else if (sizeof(x) == sizeOfDouble) { // Double
        cosx = (FP)cos(x);
    }

    return cosx;
}

FP Tan(FP x)
{
    FP tanx;

    if (sizeof(x) == sizeOfFloat) { // Float
        tanx = (FP)tanf(x);
    } else if (sizeof(x) == sizeOfDouble) { // Double
        tanx = (FP)tan(x);
    }

    return tanx;
}

FP Atan(FP x)
{
    FP atanx;

    if (sizeof(x) == sizeOfFloat) { // Float
        atanx = (FP)atanf(x);
    } else if (sizeof(x) == sizeOfDouble) { // Double
        atanx = (FP)atan(x);
    }

    return atanx;
}

FP Asin(FP x)
{
    FP asinx;
    if(Fabs(x) > 1){
        x = 1*Sign(x);
    }

    if (sizeof(x) == sizeOfFloat) { // Float
        asinx = (FP)asinf(x);
    } else if (sizeof(x) == sizeOfDouble) { // Double
        asinx = (FP)asin(x);
    }

    return asinx;
}

FP Acos(FP x)
{
    FP acosx;
    if(Fabs(x) > 1){
        x = 1*Sign(x);
    }

    if (sizeof(x) == sizeOfFloat) { // Float
        acosx = (FP)acosf(x);
    } else if (sizeof(x) == sizeOfDouble) { // Double
        acosx = (FP)acos(x);
    }

    return acosx;
}

FP Atan2(FP x, FP y)//Atan(y/x)
{
    FP atan2xy;

    if (sizeof(x) == sizeOfFloat) { // Float
        atan2xy = (FP)atan2f(x, y);
    } else if (sizeof(x) == sizeOfDouble) { // Double
        atan2xy = (FP)atan2(x, y);
    }

    return atan2xy;
}

FP Sind(FP x)
{
    return Sin(x * DEG2RAD);
}

FP Cosd(FP x)
{
    return Cos(x * DEG2RAD);
}

FP Floor(FP x)
{
    FP floorx;

    if (sizeof(x) == sizeOfFloat) { // Float
        floorx = (FP)floorf(x);
    } else if (sizeof(x) == sizeOfDouble) { // Double
        floorx = (FP)floor(x);
    }

    return floorx;
}

FP Pow (FP x, FP y)
{
    FP power;

    if (sizeof(x) == sizeOfFloat) { // Float
        power = (FP)powf(x, y);
    } else if (sizeof(x) == sizeOfDouble) { // Double
        power = (FP)pow(x, y);
    }

    return power;
}

FP Sqrt(FP x)
{
    FP sqrtx;

    if (sizeof(x) == sizeOfFloat) { // Float
        sqrtx = (FP)sqrtf(x);
    } else if (sizeof(x) == sizeOfDouble) { // Double
        sqrtx = (FP)sqrt(x);
    }

    return sqrtx;
}

FP Fabs(FP x)
{
    FP fabsx;

    if (sizeof(x) == sizeOfFloat) { // Float
        fabsx = (FP)fabsf(x);
    } else if (sizeof(x) == sizeOfDouble) { // Double
        fabsx = (FP)fabs(x);
    }

    return fabsx;
}

FP Fmod(FP x, FP y){
    return x - Floor(x/y)*y;
}

double truncate(double number, uint8_t place)
{
    const double base = 10.0;
    double multiplier;
    multiplier = pow(base, place);

    return trunc(number * multiplier) / multiplier;
}

double CentralizeAngle(const double ival)
{
   double rval = fmod( ival, TWOPI);

   if( rval > PI) {
      rval -= TWOPI;
   } else if( rval < - PI) {
      rval += TWOPI; }

   return( rval);
}

uint8_t linearRegression(uint32_t n, FP x[n], FP y[n], FP *m, FP *b, FP *r)
{
    ///
    /// \param n : number of data points
    /// \param x : array of data
    /// \param y : array of data
    /// \param m : output slope
    /// \param b : output intercept
    /// \param r : output correlation coefficient (can be NULL if you don't want it)
    ///

    FP sumx     = 0.0;
    FP sumx2    = 0.0;
    FP sumxy    = 0.0;
    FP sumy     = 0.0;
    FP sumy2    = 0.0;
    uint8_t i   = 0;
    for(i = 0; i < n; i++){
        sumx     += x[i];
        sumx2    += x[i] * x[i];
        sumxy    += x[i] * y[i];
        sumy     += y[i];
        sumy2    += y[i] * y[i];
    }
    FP denom = n * sumx2 - (sumx*sumx);
    if(denom == 0){
        // Singular matrix. can't solve the problem.
        *m = 0;
        *b = 0;
        if(r) *r = 0;
        return 1;
    }
    *m = (n * sumxy - sumx*sumy) / denom;
    *b = (sumy *sumx2 - sumx * sumxy) / denom;
    if(r != NULL){
        *r = (sumxy - sumx * sumy / n) / Sqrt((sumx2 - (sumx*sumx)/n) * (sumy2 - (sumy*sumy)/n));
    }
    return 0;
}
