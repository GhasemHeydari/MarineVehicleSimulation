#include <math.h>
#include "QUATLIB.h"
#include "Vector.h"
#include "Matrix.h"
#include "MATLAB.h"

Vector qumtp(const Vector& q, const Vector& r) {
    Vector vec1(3);
    vec1(0) = q(0) * r(1);
    vec1(1) = q(0) * r(2);
    vec1(2) = q(0) * r(3);

    Vector vec2(3);
    vec2(0) = r(0) * q(1);
    vec2(1) = r(0) * q(2);
    vec2(2) = r(0) * q(3);

    Vector vec3(3);
    vec3(0) = q(2) * r(3) - q(3) * r(2);
    vec3(1) = q(3) * r(1) - q(1) * r(3);
    vec3(2) = q(1) * r(2) - q(2) * r(1);

    Vector vec = vec1 + vec2 + vec3;

    // Calculate scalar portion of quaternion product
    // scalar = s1*s2 - dot(v1,v2)
    double scalar = q(0) * r(0) - q(1) * r(1) - q(2) * r(2) - q(3) * r(3);

    Vector result(4);
    result(0) = scalar;
    result.setSubVector(1, vec);

    return result;
}

Matrix Smat(const Vector& x) {
    double k1 = x(0);
    double k2 = x(1);
    double k3 = x(2);

    Matrix M(3, 3);
    M(0, 0) = 0;
    M(0, 1) = -k3;
    M(0, 2) = k2;
    M(1, 0) = k3;
    M(1, 1) = 0;
    M(1, 2) = -k1;
    M(2, 0) = -k2;
    M(2, 1) = k1;
    M(2, 2) = 0;

    return M;
}

Vector q_dot_P(const Vector& q, const Vector& w) {
    Vector w4(4);
    w4.setSubVector(1, w);
    return quatmultiply(q, w4) / 2;
}

Vector quatmultiply(const Vector& q, const Vector& r) {
//    Vector vec1(3);
//    vec1(0) = q(0) * r(1);
//    vec1(1) = q(0) * r(2);
//    vec1(2) = q(0) * r(3);
//    Vector vec2(3);
//    vec2(0) = r(0) * q(1);
//    vec2(1) = r(0) * q(2);
//    vec2(2) = r(0) * q(3);
//    Vector vec3(3);
//    vec3(0) = q(2) * r(3) - q(3) * r(2);
//    vec3(1) = q(3) * r(1) - q(1) * r(3);
//    vec3(2) = q(1) * r(2) - q(2) * r(1);
//    Vector vec = vec1 + vec2 + vec3;
//    // Calculate scalar portion of quaternion product
//    // scalar = s1*s2 - dot(v1,v2)
//    double scalar = q(0) * r(0) - q(1) * r(1) - q(2) * r(2) - q(3) * r(3);
//    Vector res(4);
//    res(0) = scalar;
//    res.setSubVector(1, vec);

    // Edited by Ghasem
    double q1, q2, q3,q4;
    q1 = q(0); q2 = q(1); q3 = q(2); q4 = q(3);
    Matrix aa = zeros(4,4);
    aa(0,0) =  q4; aa(0,1) =  q3; aa(0,2) = -q2; aa(0,3) =  q1;
    aa(1,0) = -q3; aa(1,1) =  q4; aa(1,2) =  q1; aa(1,3) =  q2;
    aa(2,0) =  q2; aa(2,1) = -q1; aa(2,2) =  q4; aa(2,3) =  q3;
    aa(3,0) = -q1; aa(3,1) = -q2; aa(3,2) = -q3; aa(3,3) =  q4;

    Vector cc = aa * r;

    return cc;
}
Vector CreateFromAxisAngle(Vector axis, double angle){ //This method is created by Ghasem

    double Sin = sin(angle / 2);
    double Cos = cos(angle / 2);

    Vector result = zeros(4);
    result(0) = axis(0) * Sin;
    result(1) = axis(1) * Sin;
    result(2) = axis(2) * Sin;
    result(3) = Cos;

    return result;
}

Vector conjugate(const Vector& q){
    Vector temp = zeros(4);
    temp(0) = -q(0);
    temp(1) = -q(1);
    temp(2) = -q(2);
    temp(3) = q(3);
    return temp;
}
Vector rotationQ(const Vector& v1,const Vector& v2){
	Vector result= zeros(3);
	double two = 2.0;
	double i = -v2(0);
	double j = -v2(1);
	double k = -v2(2);
    double u =  v2(3);

	double ii = i * i;
	double jj = j * j;
	double kk = k * k;

	double ui = u * i;
	double uj = u * j;
	double uk = u * k;
	double ij = i * j;
	double ik = i * k;
	double jk = j * k;
	result(0) =+v1(0)
	           - (two * v1(0) * (jj + kk))
	           + (two * v1(1) * (ij - uk))
	           + (two * v1(2) * (ik + uj));

	result(1) =+v1(1)
	           + (two * v1(0) * (ij + uk))
	           - (two * v1(1) * (ii + kk))
	           + (two * v1(2) * (jk - ui));

	result(2) =+v1(2)
	           + (two * v1(0) * (ik - uj))
	           + (two * v1(1) * (jk + ui))
	           - (two * v1(2) * (ii + jj));
	return result;

}
Matrix DCMb2n(const Vector& q) {
    Matrix smat = Smat(q.subVector(1, 3));
    return eye(3, 3) + 2 * q(0) * smat + 2 * smat * smat;
}

Matrix quat2dcm(const Vector& q) {
    double q1 = q(0);
    double q2 = q(1);
    double q3 = q(2);
    double q4 = q(3);

    Matrix Rq(3, 3);
    Rq(0, 0) = 1 - (2*(q2*q2 + q3*q3));;
    Rq(0, 1) = 2 * (q1 * q2 + q3 * q4);
    Rq(0, 2) = 2 * (q1 * q3 - q2 * q4);
    Rq(1, 0) = 2 * (q1 * q2 - q3 * q4);
    Rq(1, 1) = 1 - (2*(q1*q1 + q3*q3));;
    Rq(1, 2) = 2 * (q2 * q3 + q1 * q4);
    Rq(2, 0) = 2 * (q1 * q3 + q2 * q4);
    Rq(2, 1) = 2 * (q2 * q3 - q1 * q4);
    Rq(2, 2) = 1 - (2*(q1*q1 + q2*q2));;

    return Rq;
}

Vector dcm2quat(const Matrix& dcm) {
    //  DCM2QUAT Convert direction cosine matrix to quaternion.
    //   Q = DCM2QUAT( N ) calculates the quaternion, Q, for given
    //   direction cosine matrix, N.   Input N is a 3-by-3 matrix of
    //   orthogonal direction cosine matrix.  The direction cosine matrix performs the
    //   coordinate transformation of a vector in inertial axes to a vector in
    //   body axes.  Q returns an 1-by-4 matrix containing M quaternions. Q has
    //   its scalar number as the first column.
    //
    // q = dcm2quat(dcm)

    Vector q(4, 0.0);
    double tr = dcm(0, 0) + dcm(1, 1) + dcm(2, 2);
    Vector d = dcm.diag();

    if (tr > 0.0) {
        double sqtrp1 = sqrt(tr + 1.0)*2;
        q(3) = 0.25 * sqtrp1;
        q(0) = (dcm(1, 2) - dcm(2, 1)) / ( sqtrp1);
        q(1) = (dcm(2, 0) - dcm(0, 2)) / ( sqtrp1);
        q(2) = (dcm(0, 1) - dcm(1, 0)) / ( sqtrp1);

    } else if ((d(0) >= d(1)) && (d(0) >= d(2))){

        double s = sqrt(1 + d(0) - d(1) - d(2)) * 2;
        q(3) = (dcm(1, 2) - dcm(2, 1)) / s;
        q(0) = 0.25 * s;
        q(1) = (dcm(0, 1) + dcm(1, 0)) / s;
        q(2) = (dcm(0, 2) + dcm(2, 0)) / s;

    }else if(d(1) > d(2)){

        double s = sqrt(1 + d(1) - d(0) - d(2)) * 2;
        q(3) = (dcm(2, 0) - dcm(0, 2)) / s;
        q(0) = (dcm(1, 0) + dcm(0, 1)) / s;
        q(1) = 0.25 * s;
        q(2) = (dcm(2, 1) + dcm(1, 2)) / s;

    }else{

        double s = sqrt(1 + d(2) - d(0) - d(1)) * 2;
        q(3) = (dcm(0, 1) - dcm(1, 0)) / s;
        q(0) = (dcm(2, 0) + dcm(0, 2)) / s;
        q(1) = (dcm(2, 1) + dcm(1, 2)) / s;
        q(2) = 0.25 * s;
    }
    return q;
}

Vector dcm2angle(const Matrix& dcm) {
    //  DCM2ANGLE Create rotation angles from direction cosine matrix.
    //   [R1 R2 R3]  = DCM2ANGLE( N ) calculates the set of rotation angles,
    //   R1, R2, R3, for a given direction cosine matrix, N.   N is a 3-by-3
    //   matrix containing orthogonal direction cosine matrice. R1 returns
    //   the first rotation angles.  R2 returns the second
    //   rotation angles.  R3 returns the third rotation angles.
    //   Rotation angles are output in radians.
    //   The rotation sequence is 'ZYX' where the order of rotation
    //   angles for the rotation are R1 = Z Axis Rotation, R2 = Y Axis
    //   Rotation, and R3 = X Axis Rotation.
    //
    //   [yaw, pitch, roll] = dcm2angle( dcm )

    Vector euler(3, 0.0);
    euler(0) = atan2(dcm(0, 1), dcm(0, 0));
    euler(1) = asin(-dcm(0, 2));
    euler(2) = atan2(dcm(1, 2), dcm(2, 2));
    return euler;
}

Matrix angle2dcm(const Vector& euler) {
    //  ANGLE2DCM Create direction cosine matrix from rotation angles.
    //   N = ANGLE2DCM( R1, R2, R3 ) calculates the direction cosine matrix, N,
    //   for a given set of rotation angles, R1, R2, R3.   R1 is the
    //   first rotation angles.  R2 is the second rotation angles.  R3
    //   is the third rotation angles.  N returns an 3-by-3
    //   matrix containing direction cosine matrices.  Rotation angles are
    //   input in radians.
    //   The rotation sequence is 'ZYX' where the order of rotation
    //   angles for the rotation are R1 = Z Axis Rotation, R2 = Y Axis
    //   Rotation, and R3 = X Axis Rotation.
    //
    //   dcm = angle2dcm( yaw, pitch, roll ).
    double c0 = cos(euler(0));
    double c1 = cos(euler(1));
    double c2 = cos(euler(2));
    double s0 = sin(euler(0));
    double s1 = sin(euler(1));
    double s2 = sin(euler(2));

    Matrix dcm(3, 3, 0.0);
    dcm(0, 0) = c1 * c0;
    dcm(0, 1) = c1 * s0;
    dcm(0, 2) = -s1;
    dcm(1, 0) = s2 * s1 * c0 - c2 * s0;
    dcm(1, 1) = s2 * s1 * s0 + c2 * c0;
    dcm(1, 2) = s2 * c1;
    dcm(2, 0) = c2 * s1 * c0 + s2 * s0;
    dcm(2, 1) = c2 * s1 * s0 - s2 * c0;
    dcm(2, 2) = c2 * c1;
    return dcm;
}

Matrix angle2dcm(const double yaw, const double pitch, const double roll) {
    //  ANGLE2DCM Create direction cosine matrix from rotation angles.
    //   N = ANGLE2DCM( R1, R2, R3 ) calculates the direction cosine matrix, N,
    //   for a given set of rotation angles, R1, R2, R3.   R1 is the
    //   first rotation angles.  R2 is the second rotation angles.  R3
    //   is the third rotation angles.  N returns an 3-by-3
    //   matrix containing direction cosine matrices.  Rotation angles are
    //   input in radians.
    //   The rotation sequence is 'ZYX' where the order of rotation
    //   angles for the rotation are R1 = Z Axis Rotation, R2 = Y Axis
    //   Rotation, and R3 = X Axis Rotation.
    //
    //   dcm = angle2dcm( yaw, pitch, roll ).
    double c0 = cos(yaw);
    double c1 = cos(pitch);
    double c2 = cos(roll);
    double s0 = sin(yaw);
    double s1 = sin(pitch);
    double s2 = sin(roll);

    Matrix dcm(3, 3, 0.0);
    dcm(0, 0) = c1 * c0;
    dcm(0, 1) = c1 * s0;
    dcm(0, 2) = -s1;
    dcm(1, 0) = s2 * s1 * c0 - c2 * s0;
    dcm(1, 1) = s2 * s1 * s0 + c2 * c0;
    dcm(1, 2) = s2 * c1;
    dcm(2, 0) = c2 * s1 * c0 + s2 * s0;
    dcm(2, 1) = c2 * s1 * s0 - s2 * c0;
    dcm(2, 2) = c2 * c1;
    return dcm;
}

Vector Euler2Quat(const Vector &euler){
    double yaw   = euler(0);
    double pitch = euler(1);
    double roll  = euler(2);

    double hr = roll  * 0.5000;
    double hp = pitch * 0.5000;
    double hy = yaw   * 0.5000;

    double shr = sin(hr);
    double chr = cos(hr);
    double shp = sin(hp);
    double chp = cos(hp);
    double shy = sin(hy);
    double chy = cos(hy);

    Vector result = zeros(4);
    result(0) = (shy * shp * chr) + (chy * chp * shr);
    result(1) = (shy * chp * chr) + (chy * shp * shr);
    result(2) = (chy * shp * chr) - (shy * chp * shr);
    result(3) = (chy * chp * chr) - (shy * shp * shr);

    return result;
}

Vector quaternionDot(const Vector& q, const Vector& w) {
    assert(q.length() == 4);
    assert(w.length() == 3);

    Matrix Q(4, 3);

    Q(0, 0) = -q(1);
    Q(0, 1) = -q(2);
    Q(0, 2) = -q(3);

    Q(1, 0) = q(0);
    Q(1, 1) = -q(3);
    Q(1, 2) = q(2);

    Q(2, 0) = q(3);
    Q(2, 1) = q(0);
    Q(2, 2) = -q(1);

    Q(3, 0) = -q(2);
    Q(3, 1) = q(1);
    Q(3, 2) = q(0);

    //timesEquals(times(Q, w), 1. / 2.);
    return ((Q * w) * 0.5);
}


Matrix xAngle2Dcm(const double phi) {
    double c = cos(phi);
    double s = sin(phi);

    Matrix dcm(3, 3);
    dcm(0, 0) = 1;
    dcm(0, 1) = 0;
    dcm(0, 2) = 0;
    dcm(1, 0) = 0;
    dcm(1, 1) = c;
    dcm(1, 2) = s;
    dcm(2, 0) = 0;
    dcm(2, 1) = -s;
    dcm(2, 2) = c;

    return dcm;
}

Matrix yAngle2Dcm(const double phi) {
    double c = cos(phi);
    double s = sin(phi);

    Matrix dcm(3, 3);
    dcm(0, 0) = c;
    dcm(0, 1) = 0;
    dcm(0, 2) = -s;
    dcm(1, 0) = 0;
    dcm(1, 1) = 1;
    dcm(1, 2) = 0;
    dcm(2, 0) = s;
    dcm(2, 1) = 0;
    dcm(2, 2) = c;

    return dcm;
}

Matrix zAngle2Dcm(const double phi) {
    double c = cos(phi);
    double s = sin(phi);

    Matrix dcm(3, 3);
    dcm(0, 0) = c;
    dcm(0, 1) = s;
    dcm(0, 2) = 0;
    dcm(1, 0) = -s;
    dcm(1, 1) = c;
    dcm(1, 2) = 0;
    dcm(2, 0) = 0;
    dcm(2, 1) = 0;
    dcm(2, 2) = 1;

    return dcm;
}
Vector aa2quat(const Vector& axis, const double angle){
	Vector q = zeros(4);
	q(3)=1;
    double half = 0.50000000000000000000000000000;
    double theta = angle * half;

    double s = sin (theta);
    double c = cos (theta);

    q(0) = axis(0) * s;
    q(1) = axis(1) * s;
    q(2) = axis(2) * s;
    q(3) = c;
    return q;

}
Vector ypr2quat(double yaw, double pitch , double roll){
	Vector q = zeros(4);
	double half = 0.50000000000000000000000000000;
	            //Yaw = Heading == Y,  Pitch = attitude == Z, Roll = Bank == X
	double hr = roll * half;
	double hp = pitch * half;
	double hy = yaw * half;

    double shr = sin(hr);
    double chr = cos(hr);
    double shp = sin(hp);
    double chp = cos(hp);
    double shy = sin(hy);
    double chy = cos(hy);

    q(0) = (shy * shp * chr) + (chy * chp * shr);// +c1 c2 s3 (chy * chp * shr) + (shy * shp * chr);
	q(1) = (shy * chp * chr) + (chy * shp * shr);// s1 c2 c3 +c1 s2 s3(shy * chp * chr) - (chy * shp * shr);
	q(2) = (chy * shp * chr) - (shy * chp * shr);// c1 s2 c3 -s1 c2 s3(chy * chp * chr) - (shy * shp * shr);
	                                                             //            (chy * shp * chr) + (shy * chp * shr);
	q(3) = (chy * chp * chr) - (shy * shp * shr); //c1 c2 c3 -s1 s2 s3
	return q;
}

Vector QuaternionError(const Vector &quaternionDesired, const Vector &quaternion)
{
    Vector quaternionError = Vector(4);
    //q3 is the scalar value of quaternion
    quaternionError(0) = -quaternionDesired(3) * quaternion(0) - quaternionDesired(2) * quaternion(1) + quaternionDesired(1) * quaternion(2) + quaternionDesired(0) * quaternion(3);
    quaternionError(1) = +quaternionDesired(2) * quaternion(0) - quaternionDesired(3) * quaternion(1) - quaternionDesired(0) * quaternion(2) + quaternionDesired(1) * quaternion(3);
    quaternionError(2) = -quaternionDesired(1) * quaternion(0) + quaternionDesired(0) * quaternion(1) - quaternionDesired(3) * quaternion(2) + quaternionDesired(2) * quaternion(3);
    quaternionError(3) = +quaternionDesired(0) * quaternion(0) + quaternionDesired(1) * quaternion(1) + quaternionDesired(2) * quaternion(2) + quaternionDesired(3) * quaternion(3);

    quaternionError.normalize(2);
    if (quaternionError(3) < 0)
        quaternionError = -1 * quaternionError;

    return quaternionError;
}
