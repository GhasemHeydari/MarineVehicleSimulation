#ifndef QUATLIB_H
#define QUATLIB_H

class Vector;
class Matrix;

Vector qumtp(const Vector& q, const Vector& r);
Matrix Smat(const Vector& x);
Vector q_dot_P(const Vector& q, const Vector& w);
Vector quatmultiply(const Vector& q, const Vector& r);
Vector conjugate(const Vector& q);
Vector CreateFromAxisAngle(Vector axis, double angle);
Vector rotationQ(const Vector& v1,const Vector& v2);
Matrix DCMb2n(const Vector& q);

Matrix xAngle2Dcm(const double phi);
Matrix yAngle2Dcm(const double phi);
Matrix zAngle2Dcm(const double phi);

Vector dcm2quat(const Matrix& dcm);
Vector dcm2angle(const Matrix& dcm);
Matrix angle2dcm(const Vector& euler);
Matrix angle2dcm(const double yaw, const double pitch, const double roll);
Vector Euler2Quat(const Vector& euler); //This method is created by Ghasem
Matrix quat2dcm(const Vector& V);
Vector quaternionDot(const Vector& q, const Vector& w);
Vector aa2quat(const Vector& axis, const double angle);
Vector ypr2quat(double yaw, double pitch, double roll);

Vector QuaternionError(const Vector &quaternionDesired, const Vector &quaternion);

#endif // QUATLIB_H
