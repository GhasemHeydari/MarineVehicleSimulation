#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#include "Vector.h"
#include "Matrix.h"
#include "MATLAB.h"

//===================================================
// Costructors and destructors
//===================================================

Vector::Vector() :
    m_length(0), m_body(NULL) {
}

Vector::Vector(int length) :
    m_length(length), m_body(new double[length]) {
	for (int i = 0; i < m_length; i++) {
		at(i) = 0;
	}
}

Vector::Vector(int length, double fillValue) :
    m_length(length), m_body(new double[length]) {
	for (int i = 0; i < m_length; i++) {
        at(i) = fillValue;
    }
}

Vector::Vector(int length, int index, double Value):
    m_length(length), m_body(new double[length]) {
    for (int i = 0; i < m_length; i++) {
        at(i) = 0;
    }
    at(index) = Value;
}

Vector::Vector(int length, const double* body) :
    m_length(length), m_body(new double[length]) {
    for (int i = 0; i < m_length; i++)
        at(i) = body[i];
}

Vector::Vector(const Vector & v) :
    m_length(v.m_length), m_body(new double[v.m_length]) {
	for (int i = 0; i < m_length; i++) {
        at(i) = v(i);
	}
}

Vector::~Vector(void) {
    if (m_body) {
        delete[] m_body;
    }
}

//===================================================
// Operators
//===================================================

void Vector::operator=(const Vector& V) {
    if (this != &V) {
        if (m_length != V.m_length) {
            m_length = V.m_length;
            if (m_body) {
                delete[] m_body;
            }
            m_body = new double[m_length];
        }

        for (int i = 0; i < m_length; i++) {
            at(i) = V(i);
        }
    }
}

void Vector::operator=(double r) {
    for (int i = 0; i < m_length; i++) {
        at(i) = r;
    }
}

bool Vector::operator==(const Vector & V) const {
    if (m_length != V.m_length) {
        return false;
    }
    for (int i = 0; i < m_length; i++) {
        if (at(i) != V(i)) {
            return false;
        }
    }
    return true;
}

bool Vector::operator!=(const Vector & V) const {
	 return !((*this) == V);
}

void Vector::sumOf(const Vector& lhs, const Vector& rhs) {
    assert(length() == lhs.length());
    assert(length() == rhs.length());

    for (int i = 0; i < m_length; i++) {
        at(i) = lhs(i) + rhs(i);
    }
}

void Vector::sumOf(const Vector& lhs, double rhs) {
    assert(length() == lhs.length());

    for (int i = 0; i < m_length; i++) {
        at(i) = lhs(i) + rhs;
    }
}

void Vector::timesOf(const Vector& src, double r) {
    assert(length() == src.length());

    for (int i = 0; i < m_length; i++) {
        at(i) = src(i) * r;
    }
}

void Vector::diffOf(const Vector& lhs, const Vector& rhs) {
    assert(length() == lhs.length());
    assert(length() == rhs.length());

    for (int i = 0; i < m_length; i++) {
        at(i) = lhs(i) - rhs(i);
    }
}

void Vector::timesOf(const Matrix& M, const Vector& V) {
    assert(length() == M.rows());
    assert(M.cols() == V.length());

    for (int i = 0; i < M.rows(); i++) {
        double s = 0.0;
        for (int k = 0; k < M.cols(); k++) {
            s += M(i, k) * V(k);
        }
        at(i) = s;
    }
}

void Vector::timesOf(const Vector& V, const Matrix& M) {
    assert(length() == M.cols());
    assert(M.rows() == V.length());

    for (int j = 0; j < M.cols(); j++) {
        double s = 0;
        for (int k = 0; k < M.rows(); k++) {
            s += V(k) * M(k, j);
        }
        at(j) = s;
    }
}

Vector Vector::operator * (const Matrix & M) const {
    assert(length() == M.rows());

    Vector c(M.cols());
    double s;
    int j, k;
    for (j = 0; j < M.cols(); j++) {
        s = 0;
        for (k = 0; k < M.rows(); k++) {
            s += at(k) * M(k, j);
        }
        c(j) = s;
    }
    return c;
}

void Vector::operator += (const Vector & V) {
    assert(length() == V.length());

    for (int n = 0; n < m_length; n++) {
        at(n) += V(n);
    }
}

void Vector::operator -= (const Vector & V) {
    assert(length() == V.length());

    for (int n = 0; n < m_length; n++) {
        at(n) -= V(n);
    }
}

void Vector::operator += (double r) {
    for (int n = 0; n < m_length; n++) {
        at(n) += r;
    }
}

void Vector::operator -= (double r) {
    for (int n = 0; n < m_length; n++) {
        at(n) -= r;
    }
}

Vector Vector::operator * (const Vector& V) const {
    assert(length() == V.length());

    Vector s(length());
    for (int i = 0; i < m_length; i++) {
        s(i) = at(i) * V(i);
    }
    return s;
}

Vector Vector::operator / (const Vector& V) const {
    assert(length() == V.length());

    Vector s(length());
    for (int i = 0; i < m_length; i++) {
        s(i) = at(i) / V(i);
    }
    return s;
}

void Vector::operator *= (double r) {
    for (int n = 0; n < m_length; n++) {
        at(n) *= r;
    }
}

void Vector::operator /= (double r) {
    for (int n = 0; n < m_length; n++) {
        at(n) /= r;
    }
}

double Vector::norm1() const{
	double temp =0;
	for(int i =0; i< m_length ;i++){
		temp += fabs(at(i));
	}
	return (temp);
}
double Vector::normInf()const{
	int maxIndex =0;
	for(int i = 0 ; i < m_length;i++ ){
		if(fabs(at(i)) > fabs(at(maxIndex))){
			maxIndex = i;
		}
	}
	return fabs(at(maxIndex));
}
double Vector::l2Norm() const {
    return sqrt(vecSqr());
}

double Vector::vecSqr() const {
    double s = 0;
    for (int i = 0; i < m_length; i++) {
        s += sqr(at(i));
    }
    return s;
}

double Vector::sum() const {
    double s = 0;
    for (int i = 0; i < m_length; i++) {
        s += at(i);
    }
    return s;
}

void Vector::normalize(int norm) {
	switch(norm){
	case 0:
		this->operator /=(normInf());
	case 1:
		this->operator /=(norm1());
	case 2:
		this->operator /=(l2Norm());
	default:
		this->operator /=(l2Norm());
	}
}

void Vector::copyOf(const Vector& src) {
    assert(length() == src.length());

    for (int i = 0; i < m_length; i++) {
        at(i) = src(i);
    }
}

void Vector::normalizeOf(const Vector& V) {
    assert(length() == V.length());

    double s = V.l2Norm();
    for (int i = 0; i < m_length; i++) {
        at(i) = V(i) / s;
    }
}

void Vector::absOf(const Vector& V) {
    assert(length() == V.length());

    for (int i = 0; i < m_length; i++) {
        at(i) = fabs(V(i));
    }
}

void Vector::invOf(const Vector& src) {
    assert(length() == src.length());

    for (int i = 0; i < m_length; i++) {
        at(i) = 1 / src(i);
    }
}

void Vector::sqrOf(const Vector& src) {
    assert(length() == src.length());

    for (int i = 0; i < m_length; i++) {
        at(i) = sqr(src(i));
    }
}

double Vector::angleWith(const Vector &V) const {
    return acos(dot(V) / (l2Norm() * V.l2Norm()));
}

void Vector::clear()
{
    for(int i = 0; i < m_length; i++) {
        at(i) = 0;
    }
}

void Vector::catOf(const Vector& V1, const Vector& V2) {
    assert(length() == V1.length() + V2.length());

    int i = 0;
    int len1 = V1.length();

    for (; i < len1; i++) {
        at(i) = V1(i);
    }

    for (; i < m_length; i++) {
        at(i) = V2(i - len1);
    }
}
void Vector::catOf(const Vector& V1, const Vector& V2, const Vector& V3) {
    assert(length() == V1.length() + V2.length() + V3.length());

    int i = 0;
    int len1 = V1.length();

    for (; i < len1; i++) {
        at(i) = V1(i);
    }

    int len2 = len1 + V2.length();

    for (; i < len2; i++) {
        at(i) = V2(i - len1);
    }

    for (; i < m_length; i++) {
        at(i) = V3(i - len2);
    }
}

/**
 * @brief Vector::pushBack is a method that shifts all vector values one step to the left and inserts
 * the given "Value" at the last (rightmost) vector element, discarding the first (leftmost) value.
 * @param Value is the "Value" to be inserted at the last vector element.
 */
void Vector::pushBack(const double Value){
    for (int i = 0; i < m_length-1; i++)
        at(i) = at(i+1);
    at(m_length-1) = Value;
}

void Vector::arrayTimesOf(const Vector& V1, const Vector& V2) {
    assert(length() == V1.length());
    assert(length() == V2.length());

    for (int i = 0; i < m_length; i++) {
        at(i) = V1(i) * V2(i);
    }
}

void Vector::subVectorOf(const Vector& V, int i0) {
    assert(i0 >= 0);
    assert(length() == V.length() - i0);

    for (int i = 0; i < m_length; i++) {
        at(i) = V(i0 + i);
    }
}

void Vector::setSubVector(int start, const Vector& sub) {
    assert(start >= 0);
    assert(length() >= start + sub.length());

    for (int i = 0; i < sub.m_length; i++) {
        m_body[i + start] = sub(i);
    }
}
void Vector::setSubVector(int start,int count, const Vector& sub) {
    assert(start >= 0);
    assert(length() >= start + count);

    for (int i = 0; i < count; i++) {
        m_body[i + start] = sub(i);
    }
}

double Vector::dot(const Vector& u) const {
    assert(length() == u.length());

    double s = 0;
    for (int i = 0; i < m_length; i++) {
        s += at(i) * u(i);
    }

    return s;
}

void Vector::crossProductOf(const Vector& u, const Vector& v) {
    assert(length() == 3);
    assert(u.length() == 3);
    assert(v.length() == 3);

    at(0) = u(1) * v(2) - u(2) * v(1);
    at(1) = u(2) * v(0) - u(0) * v(2);
    at(2) = u(0) * v(1) - u(1) * v(0);
}

void Vector::unSkewOf(const Matrix& M) {
    assert(length() == 3);
    assert(M.rows() == 3);
    assert(M.cols() == 3);

    at(0) = M(2, 1);
    at(1) = M(0, 2);
    at(2) = M(1, 0);
}

int Vector::findIndexOfMaximum() const {
    int maxInd = 0;
    for (int i = 1; i < m_length; i++) {
        if (at(i) > at(maxInd)) {
            maxInd = i;
        }
    }
    return maxInd;
}
int Vector::findIndexOfAbsoluteMaximum() const {
    int maxInd = 0;
    for (int i = 1; i < m_length; i++) {
        if (fabs(at(i)) > fabs( at(maxInd))) {
            maxInd = i;
        }
    }
    return maxInd;
}

int Vector::findIndexOfMinimum() const {
    int imin = 0;
    for (int i = 1; i < m_length; i++) {
        if (at(i) < at(imin)) {
            imin = i;
        }
    }
    return imin;
}

void Vector::GetSortedIndexesMinToMax(int* indexes) const {
	 Vector cpy = *this; // Create a copy of Vector
	 int i;

	 for (i = 0; i < m_length; i++) {
		  indexes[i] = i;
	 }

	 for (i = 0; i < m_length; i++) {
        for (int j = i + 1; j < m_length; j++) {
            if (cpy(j) < cpy(i)) {
                double temp = cpy(i);
                cpy(i) = cpy(j);
                cpy(j) = temp;

                int itemp = indexes[i];
                indexes[i] = indexes[j];
                indexes[j] = itemp;
            }
        }
    }
}

void Vector::GetSortedIndexesMaxToMin(int* indexes) const {
	 Vector cpy = *this; // Create a copy of Vector
	 int i;
	 for (i = 0; i < m_length; i++) {
		  indexes[i] = i;
	 }

	 for (i = 0; i < m_length; i++) {
        for (int j = i + 1; j < m_length; j++) {
            if (cpy(j) > cpy(i)) {
                double temp = cpy(i);
                cpy(i) = cpy(j);
                cpy(j) = temp;

                int itemp = indexes[i];
                indexes[i] = indexes[j];
                indexes[j] = itemp;
            }
        }
    }
}

Matrix Vector::diag() const {
    Matrix M(m_length, m_length, 0.0);
    for (int i = 0; i < m_length; i++) {
        M(i, i) = at(i);
    }
    return M;
}

Matrix Vector::Vec2Mat() const
{
    Vector Bvec = *this;
    Matrix B    = Matrix(Bvec.length(),1);
    for (int i = 0; i < Bvec.length(); i++){
        B(i,0) = Bvec(i);
    }
    return B;
}

//======================================================================================================
// Implementation of some Generous allocation method, please don't use them!
//======================================================================================================

Vector Vector::arrayTimes(const Vector& v) const {
    assert(length() == v.length());

    Vector r(m_length);

    for (int i = 0; i < m_length; i++) {
        r(i) = at(i) * v(i);
    }
    return r;
}

Vector Vector::arrayDivide(const Vector &v) const
{
    assert(length() == v.length());

    Vector r(m_length);

    for (int i = 0; i < m_length; i++) {
        r(i) = at(i) / v(i);
    }
    return r;
}

Vector Vector::subVector(int start, int len) const {
    assert(start >= 0);
    assert(len >= 0);
    assert(start + len <= length());

    Vector subvec(len);
    for (int i = 0; i < len; i++) {
        subvec(i) = at(start + i);
    }
    return subvec;
}

Vector Vector::subVector(int n0) const {
    assert(n0 >= 0);
    assert(n0 <= length());

    Vector subvec(m_length - n0);
    for (int i = n0; i < m_length; i++) {
        subvec(i - n0) = at(i);
    }
    return subvec;
}
Vector Vector::GetError(const Vector &Q2){
    assert(m_length == Q2.length());
    Vector Q1 = zeros(m_length);
    for(int i = 0; i < m_length; i++){
        Q1(i) = at(i);
    }
    double q1, q2, q3, q4;
    q1 = Q1(0); q2 = Q1(1); q3 = Q1(2); q4 = Q1(3);

    Matrix aa = zeros(4, 3);
    aa(0,0) =  q4;
    aa(1,0) =  q3;
    aa(2,0) = -q2;
    aa(3,0) = -q1;
    aa(0,1) = -q3;
    aa(1,1) =  q4;
    aa(2,1) =  q1;
    aa(3,1) = -q2;
    aa(0,2) =  q2;
    aa(1,2) = -q1;
    aa(2,2) =  q4;
    aa(3,2) = -q3;
    Matrix aaa = aa.transpose();

    Vector cc = -aaa * Q2;

    Vector dd = zeros(4);
    dd(0) = cc(0);
    dd(1) = cc(1);
    dd(2) = cc(2);
    dd(3) = Q2.dot(Q1);
    dd = dd.normalize();
    return dd;

//    Vector ttemp = zeros(4);
//    return ttemp;
}
Vector Vector::GetError2( Vector Q1, Vector Q2){
    double q1, q2, q3, q4;
    q1 = Q1(0); q2 = Q1(1); q3 = Q1(2); q4 = Q1(3);

    Matrix aa = zeros(4, 3);
    aa(0,0) =  q4; aa(0,1) =  q3; aa(0,2) = -q2; aa(0,3) = -q1;
    aa(1,0) = -q3; aa(1,1) =  q4; aa(1,2) =  q1; aa(1,3) = -q2;
    aa(2,0) =  q2; aa(2,1) = -q1; aa(2,2) =  q4; aa(2,3) = -q3;
    Matrix aaa = aa.transpose();

    Vector cc = -aaa * Q2;

    Vector dd = zeros(4);
    dd(0) = cc(0);
    dd(1) = cc(1);
    dd(2) = cc(2);
    dd(3) = Q2.dot(Q1);
    dd = dd.normalize();

    return dd;
}

Matrix Vector::matProduct(const Vector &V) const {
    Matrix M(m_length, V.m_length);
    for (int i = 0; i < m_length; i++) {
        for (int j = 0; j < V.m_length; j++) {
            M(i, j) = at(i) * V(j);
        }
    }
    return M;
}

Vector Vector::operator + (const Vector & V) const {
    assert(length() == V.length());

    Vector R(m_length);
    for (int i = 0; i < m_length; i++) {
        R(i) = at(i) + V(i);
    }
    return R;
}

Vector Vector::operator - (const Vector & V) const {
    assert(length() == V.length());

    Vector R(m_length);
    for (int i = 0; i < m_length; i++) {
        R(i) = at(i) - V(i);
    }
    return R;
}

Vector Vector::operator + (double r) const {
    Vector V(m_length);
    for (int i = 0; i < m_length; i++) {
        V(i) = at(i) + r;
    }
    return V;
}

Vector Vector::operator - (double r) const {
    Vector V(m_length);
    for (int i = 0; i < m_length; i++) {
        V(i) = at(i) - r;
    }
    return V;
}

Vector Vector::operator - () const {
    Vector R(m_length);
    for (int i = 0; i < m_length; i++) {
        R(i) = -at(i);
    }
    return R;
}

Vector operator + (double r, const Vector & V) {
    return V + r;
}

Vector operator - (double r, const Vector & V) {
    return (-V) + r;
}

Vector operator * (double r, const Vector & V) {
    return V * r;
}

Vector operator / (double r, const Vector & V) {
    Vector U(V.length());
    for (int i = 0; i < V.length(); i++) {
        U(i) = r / V(i);
    }
    return U;
}

Vector Vector::operator * (double r) const {
    Vector V(m_length);
    for (int n = 0; n < m_length; n++) {
        V(n) = at(n) * r;
    }
    return V;
}

Vector Vector::operator / (double r) const {
    Vector V(m_length);
    for (int n = 0; n < m_length; n++) {
        V(n) = at(n) / r;
    }
    return V;
}

Matrix Vector::operator + (const Matrix& M) const {
    assert(length() == M.rows());

    Matrix R(M.rows(), M.cols());
    for (int i = 0; i < M.rows(); i++) {
        for (int j = 0; j < M.cols(); j++) {
            R(i, j) = at(i) + M(i, j);
        }
    }
    return R;
}

Matrix Vector::operator - (const Matrix& M) const {
    assert(length() == M.rows());

    Matrix R(M.rows(), M.cols());
    for (int i = 0; i < M.rows(); i++) {
        for (int j = 0; j < M.cols(); j++) {
            R(i, j) = at(i) - M(i, j);
        }
    }
    return R;
}

Vector Vector::normalize() const {
    return (*this) / l2Norm();
}

Vector Vector::signVect() const {
    Vector s(m_length);

    for (int i = 0; i < m_length; i++) {
        s(i) = signum(at(i));
    }
    return s;
}

Vector Vector::satVect() const {
    Vector s(m_length);

    for (int i = 0; i < m_length; i++) {
        s(i) = sat(at(i));
    }
    return s;
}

void Vector::saturatehWith(double limit)
{
    for(int i = 0; i < length(); i++) {
        at(i) = saturateh(at(i), limit);
    }
}

void Vector::removeDeadZone(double deadZone)
{
    for(int i = 0; i < length(); i++) {
        if (at(i) >= 0 && at(i) < deadZone) {
            at(i) = deadZone;
        } else if(at(i) < 0 && at(i) > -deadZone) {
            at(i) = -deadZone;
        }
    }
}

Vector Vector::absVect() const {
    Vector s(m_length);

    for (int i = 0; i < m_length; i++) {
        s(i) = fabs(at(i));
    }
    return s;
}

Vector Vector::devInv() const {
    Vector IV(m_length);
    for (int i = 0; i < m_length; i++) {
        IV(i) = 1 / at(i);
    }
    return IV;
}

Vector Vector::crossProduct(const Vector& u) const {
    assert(length() == 3);
    assert(u.length() == 3);

    Vector c(3);
    c(0) = m_body[1] * u(2) - m_body[2] * u(1);
    c(1) = m_body[2] * u(0) - m_body[0] * u(2);
    c(2) = m_body[0] * u(1) - m_body[1] * u(0);

    return c;
}

Matrix Vector::skew() const {
    assert(length() == 3);

    Matrix M(3, 3);
    M(0, 0) = 0;
    M(0, 1) = -at(2);
    M(0, 2) = at(1);

    M(1, 0) = at(2);
    M(1, 1) = 0;
    M(1, 2) = -at(0);

    M(2, 0) = -at(1);
    M(2, 1) = at(0);
    M(2, 2) = 0;

    return M;
}

void Vector::printVec() const {
    printf("\n[ ");
    for (int i = 0; i < m_length; i++) {
        printf("%.15G\t", at(i));
    }
    printf("]\n");
}

void Vector::print() const {
    for(int i = 0; i < m_length; i++) {
        printf("%.15G\n", at(i));
    }
    printf("\n");
}

bool Vector::anyGreatherThan0() const
{
    for (int i = 0; i < m_length; i++) {
		if (at(i) > 0) {
			return true;
		}
	}
	return false;
}

bool Vector::anyLowerThan0() const
{
    for (int i = 0; i < m_length; i++) {
		if (at(i) < 0) {
			return true;
		}
	}
	return false;
}


double Vector::mean() const
{
    return sum() / m_length;
}

double Vector::var() const
{
	double m = mean();
    double n2 = vecSqr() / m_length;

	return n2 - m * m;
}

void Vector::sqrInPlase()
{
    for (int i = 0; i < m_length; i++) {
		at(i) = sqr(at(i));
	}
}
