#ifndef CONSTANTSANDMATHEMATICS_H
#define CONSTANTSANDMATHEMATICS_H

#include <stdio.h>
#include <inttypes.h>
#include <stdint.h>
#include <math.h>
#include <stdlib.h>
#include <stdbool.h>

//-*-Type-*-
typedef float customFloatingPoint;
typedef customFloatingPoint FP;

//-*-Numbers-*-
#define One 1
#define Two 2
#define Three 3
#define Four 4
#define Five 5
#define Six 6
#define Seven 7
#define Eight 8
#define Nine 9
#define Ten 10
#define hundredAndEighty 180

#define TLElength 256

// Programming Constants
static const uint8_t sizeOfFloat  = 4;
static const uint8_t sizeOfDouble = 8;

// General Constants
static const double HOURSPERDAY      = 24;
static const double SECONDSPERDAY    = 86400;
static const double MINUTESPERHOUR   = 60;
static const double SECONDSPERMINUTE = 60;
static const double nanoTeslaToTesla = 1e-9;
static const double MetersToKM       = 0.001;

// Geometric Constants
static const double PI          = 3.141592653589793;
static const double TWOPI       = 6.283185307179586;
static const double PIOVER2     = 1.570796326794897;
static const double DEG2RAD     = 0.017453292519943;
static const double RAD2DEG     = 57.295779513082323;
static const double ARCSEC2RAD  = 4.848136811095360e-06;

// Planetary Constants (Fundamentals of Astrodynamics and Applications, D. Vallado)
static const double MU_EARTH     = 3.986004415e14;          // Earth's gravitational parameter (m^3/s^2)
static const double MU_Moon      = 4.902799e12;             // Moon's gravitational parameter m^3/s^2
static const double MU_Sun       = 1.32712428e20;           // Sun's gravitational parameter m^3/s^2
static const double OMEGA_EARTH  = 7.2921158546819492e-5;   // rad/sec
static const double RADIUS_EARTH = 6.378137019924612e+06;   // Earth's equatorial radius in meters
static const double RADIUS_SUN   = 696000000;               // Sun's radius in meters
static const double F_Earth      = 0.003352810664747;       // Earth's flattening parameter
static const double e_Earth      = 0.08181919084;           // Eccentricity of Earth in Ellipsoid Model
static const double MEANEPS      = 0.4090928;               // Mean obliquity of ecliptic in radians
static const double AU           = 1.495978707e11;          // Astonomical unit (meters)
static const double RPM2RPS      = 0.104719755119660;       // RPM to rad/sec // RPM to rad/sec
static const double RPS2RPM      = 9.549296585513721;       // rad/sec to RPM


// JGM-2 Zonal Coefficients for Gravitational Model (Fundamentals of Astrodynamics and Applications, D. Vallado)
static const double J2 = +0.1082626922638815e-2;
static const double J3 = -0.2532307818191774e-5;
static const double J4 = -0.1620429990000000e-5;
static const double J5 = -0.2270711043920343e-6;
static const double J6 = +0.5408436161399631e-6;

// Solar Constants
static const double SOLARCONST = 1358;
static const double SPEEDOFLIGHT  = 299792458;

// Shadow constants (Fundamentals of Astrodynamics and Applications, D. Vallado)
static const double ALPHA_UMBRA = 0.264122358032666;       // To Degree
static const double ALPHA_PENUMBRA = 0.269007887208324;    // To Degree

// WGS consatants

#define WGS84_A         +6.37813700000000000000e+0006 /* a */
#define WGS84_INVF      +2.98257223563000000000e+0002 /* 1/f */
#define WGS84_F         +3.35281066474748071998e-0003 /* f */
#define WGS84_INVA      +1.56785594288739799723e-0007 /* 1/a */
#define WGS84_INVAA     +2.45817225764733181057e-0014 /* 1/(a^2) */
#define WGS84_B         +6.35675231424517949745e+0006 /* b */
#define WGS84_C         +5.21854008423385332406e+0005 /* c */
#define WGS84_E         +8.18191908426214947083e-0002 /* e */
#define WGS84_EE        +6.69437999014131705734e-0003 /* e^2 */
#define WGS84_EED2      +3.34718999507065852867e-0003 /* (e^2)/2 */
#define WGS84_EEEE      +4.48147234524044602618e-0005 /* e^4 */
#define WGS84_EEEED4    +1.12036808631011150655e-0005 /* (e^4)/4 */
#define WGS84_AADC      +7.79540464078689228919e+0007 /* (a^2)/c */
#define WGS84_BBDCC     +1.48379031586596594555e+0002 /* (b^2)/(c^2) */
#define WGS84_P1MEE     +9.93305620009858682943e-0001 /* 1-(e^2) */
#define WGS84_P1MEEDAA  +2.44171631847341700642e-0014 /* (1-(e^2))/(a^2) */
#define WGS84_P1MEEDB   +1.56259921876129741211e-0007 /* (1-(e^2))/b */
#define WGS84_HMIN      +2.25010182030430273673e-0014 /* (e^12)/4 */
#define WGS84_INVCBRT2  +7.93700525984099737380e-0001 /* 1/(2^(1/3)) */
#define WGS84_INV3      +3.33333333333333333333e-0001 /* 1/3 */
#define WGS84_INV6      +1.66666666666666666667e-0001 /* 1/6 */
#pragma once
// Design limits
#define MIN_LAT -90
#define MAX_LAT 90
#define MIN_LON -360
#define MAX_LON 360

static const double invaa       = WGS84_INVAA;     // 1/(a^2)
static const double aadc        = WGS84_AADC;      // (a^2)/c
static const double bbdcc       = WGS84_BBDCC;     // (b^2)/(c^2)
static const double l           = WGS84_EED2;      // (e^2)/2
static const double p1mee       = WGS84_P1MEE;     // 1-(e^2)
static const double p1meedaa    = WGS84_P1MEEDAA;  // (1-(e^2))/(a^2)
static const double Hmin        = WGS84_HMIN;      // (e^12)/4
static const double ll4         = WGS84_EEEE;      // 4*(l^2) = e^4
static const double ll          = WGS84_EEEED4;    // l^2 = (e^4)/4
static const double invcbrt2    = WGS84_INVCBRT2;  // 1/(2^(1/3))
static const double inv3        = WGS84_INV3;      // 1/3
static const double inv6        = WGS84_INV6;      // 1/6
/*****************************************************************************/
#pragma once
// Density Constants
#define nAtmosphereInervals 26
#define nF10750             60
#define deltaAltitude       20  // km
#define minAltitude         100 // km
#define maxAltitude         600 // km
#define lowFlux             65
#define mediumFlux          140
#define highFlux            250

static const double LTB[nAtmosphereInervals]    = {531.e-9,  21.8e-9, 3.12e-9, 917e-12, 345e-12, 147e-12, 69.6e-12, 35.4e-12, 18.8e-12, 10.3e-12, 5.86e-12,
                                                   3.4e-12, 2.02e-12, 1.22e-12, 746e-15, 463e-15, 292e-15, 187e-15, 121e-15, 80.4e-15, 54.4e-15, 37.7e-15,
                                                   26.8e-15, 19.6e-15, 14.7e-15, 11.4e-15};
static const double MTB[nAtmosphereInervals]    = {547e-9, 24e-9, 3.98e-9, 1.36e-9,  615e-12,  317e-12,  177e-12,  105e-12, 64.7e-12, 41.2e-12, 26.9e-12, 18e-12,
                                                   12.3e-12, 8.48e-12, 5.95e-12, 4.22e-12, 3.02e-12, 2.18e-12, 1.59e-12, 1.17e-12, 860e-15, 639e-15, 477e-15,
                                                   358e-15, 271e-15, 206e-15};
static const double HLTB[nAtmosphereInervals]   = {544e-9, 24.5e-9, 4.32e-9, 1.54e-9, 740e-12, 410e-12, 246e-12, 156e-12, 104e-12, 71.2e-12, 50e-12, 35.9e-12,
                                                   26.1e-12, 19.3e-12, 14.4e-12, 10.9e-12, 8.32e-12, 6.4e-12, 4.96e-12, 3.87e-12, 3.04e-12, 2.4e-12, 1.91e-12,
                                                   1.52e-12, 1.22e-12, 982e-15};
static const double HSTB[nAtmosphereInervals]   = {543e-9, 24.6e-9, 4.45e-9, 1.6e-9, 777e-12, 438e-12, 270e-12, 177e-12, 121e-12, 85.7e-12, 62.2e-12, 46e-12,
                                                   34.5e-12, 26.3e-12, 20.2e-12, 15.7e-12, 12.3e-12, 9.69e-12, 7.7e-12, 6.16e-12, 4.95e-12, 4.01e-12, 3.25e-12,
                                                   2.66e-12, 2.18e-12, 1.79e-12};
static const double F10750[nF10750] = {94.5, 97.8, 101.1, 104.5, 108.0, 111.4, 115.0, 118.5, 121.9, 125.4, 128.8, 132.1,
                                       135.4, 138.5, 141.6, 144.5, 147.3, 150.0, 152.6, 155.0, 157.2, 159.3, 161.3, 163.1,
                                       164.7, 166.2, 167.5, 168.6, 169.6, 170.4, 171.0, 171.5, 171.8, 171.9, 171.9, 171.8,
                                       171.5, 171.1, 170.5, 169.8, 168.9, 168.0, 166.9, 165.7, 164.4, 163.0, 161.5, 159.9,
                                       158.2, 156.5, 154.7, 152.8, 150.8, 148.8, 146.8, 144.7, 142.6, 140.5, 138.3, 136.2};

// Constants for density Models
static const double _avog   = 6.02217e+26;			// avogad is avogadros number in mks units
static const double _rgas   = 8.31432;				// rgas is the universal gas constant(joules/k mole)
static const double _fourpi = 12.566370614359173;	// fourpi is 4.0*pi
static const double _twopi  = 6.2831853071795865;	// twopi is 2.0*pi
static const double _piov4  = 0.78539816339744831;	// piov4 is pi/4.0
static const double _cons25 = 0.35355339;			// cons25 = sin(pi/4)**3
static const double _ra     = 6356.766;             // ra = polar earth radius (km)
static const double _ras    = 4.04084739788e+7;     // ras = ra**2  (km**2)

// the wm are the molecular weights in the order He, O2, N2, Ar, O and H
static const double _wm[6] = {4.0026, 31.9988, 28.0134, 39.948, 15.9994, 1.00797};

// the amw are the molecular weights in the order N2, O2, O, Ar, He, and H
static const double _amw[6] = {28.0134, 31.9988, 15.9994, 39.948,  4.0026, 1.00797};

FP Sign(FP x);
FP Sin(FP x);
FP Cos(FP x);
FP Tan(FP x);
FP Atan(FP x);
FP Asin(FP x);
FP Acos(FP x);
FP Atan2(FP x, FP y);
FP Sind(FP x);
FP Cosd(FP x);

FP Floor(FP x);
FP Sqrt(FP x);
FP Pow (FP x, FP y);
FP Fabs(FP x);
FP Fmod(FP x, FP y);

double truncate(double number, uint8_t place);
double CentralizeAngle(const double ival);
long double modulo(long double a,long double b);
uint8_t linearRegression(uint32_t n, FP x[n], FP y[n], FP *m, FP *b, FP *r);

#endif // MATHEMATIC_H
