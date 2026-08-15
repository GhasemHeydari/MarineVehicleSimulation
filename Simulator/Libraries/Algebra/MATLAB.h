#ifndef MATLAB_H
#define MATLAB_H

#include <stdlib.h>
#include <math.h>

#include "Matrix.h"
#include "Vector.h"
#include "QUATLIB.h"
#include "../Constants/ConstantsValue.h"

class Vector;
class Matrix;


double mod(const double p, const double m);
double signum(const double s);
double signum2(const double s);

int max_s(int x, int y);
double max_s(double x, double y);

int min_s(int x, int y);
double min_s(double x, double y);

double sat(const double s);
double satExpOne(const double u, const double epsilon);
double saturate(const double value, const double limit);
double saturateh(double value, double limit);
double sqr(double p);
double cub(double p);
double vatar(double a, double b);

double cosd(double x);
double sind(double x);
double acos2(double x, double y);
double angleDiff(double x, double y);

Vector perturb(const Vector& data, const double sigma);
double perturb(const double& data, const double sigma);
double round(const double& data, const double resolution);
Vector round(const Vector& data, const double resolution);

Vector lineSpaceByDelta(double start, double stop, double delta);
double randn_trig(double mu = 0.0, double sigma = 1.0);
double randn_notrig(double mu = 0.0, double sigma = 1.0);

// Matrix and Vector Constructors
Vector zeros(int n);
Matrix zeros(int n, int m);
Vector ones(int n);
Matrix ones(int n, int m);
Matrix eye(int n);
Matrix eye(int n, int m);

double deg2rad(const double deg);
double rad2deg(const double rad);

Matrix chol(const Matrix& M);
Matrix CalcCholupdate(const Matrix &Sm, const Matrix& v, int UpDown);
Matrix CalcQRdecomposition(const Matrix &S);

double t2jd(double t, double jd0);

#endif /* MATLAB_H */
