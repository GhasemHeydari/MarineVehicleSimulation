/*
 * Vector.h
 *
 *  Created on: Aug 31, 2010
 *      Author: A.Khaleghi
 */

#ifndef VECTOR_H
#define VECTOR_H


#include <assert.h>
#include "Matrix.h"

class Matrix;

class Vector {
protected:
    int m_length;
    double* m_body;

public:
    Vector();
    Vector(int length);
    Vector(int length, double fillValue);
    Vector(int length, int index, double Value);
    Vector(int length, const double* body);
    Vector(const Vector& v);

    ~Vector(void);

    int length() const;
    double* body();

    double& operator ()(int index);
    double operator ()(int index) const;

    // ats
    double& at(int i);
    double at(int i) const;

    bool operator ==(const Vector& V) const;
    bool operator !=(const Vector& V) const;

    void operator =(const Vector& V);
    void operator =(double r);

    void operator +=(const Vector& V);
    void operator -=(const Vector& V);

    void operator -=(double r);
    void operator +=(double r);
    void operator *=(double r);
    void operator /=(double r);

    // math operators
    double dot(const Vector& V) const;
    double l2Norm() const;
    double norm1() const;
    double normInf() const;
    double vecSqr() const;
    double sum() const;
    double angleWith(const Vector& V) const;

    // In place functions
    void clear();
    void normalize(int norm);
    void sqrInPlase();

    void copyOf(const Vector& src);
    void normalizeOf(const Vector& src);
    void absOf(const Vector& src);
    void invOf(const Vector& src);
    void sqrOf(const Vector& src);
    void unSkewOf(const Matrix& src);

    void sumOf(const Vector& lhs, const Vector& rhs);
    void sumOf(const Vector& lhs, double rhs);
    void diffOf(const Vector& lhs, const Vector& rhs);
    void timesOf(const Matrix& M, const Vector& V);
    void timesOf(const Vector& V, const Matrix& M);
    void timesOf(const Vector& src, double r);
    void arrayTimesOf(const Vector& V1, const Vector& V2);
    void crossProductOf(const Vector& v, const Vector& u);

    void catOf(const Vector& V1, const Vector& V2);
    void catOf(const Vector& V1, const Vector& V2, const Vector& V3);
    void pushBack(const double Value);


    void subVectorOf(const Vector& V, int i0);

    int findIndexOfMaximum() const;

    int findIndexOfAbsoluteMaximum() const;
    int findIndexOfMinimum() const;

    void GetSortedIndexesMinToMax(int* indexes) const;
    void GetSortedIndexesMaxToMin(int* indexes) const;

    Vector GetError(const Vector &v);
    Vector GetError2(Vector Q1,  Vector Q2);

    Vector operator -() const;

    Vector operator +(const Vector& V) const;
    Vector operator -(const Vector& V) const;
    Vector operator *(const Vector& V) const;
    Vector operator /(const Vector& V) const;

    Vector operator +(double r) const;
    Vector operator -(double r) const;
    Vector operator *(double r) const;
    Vector operator /(double r) const;

    Matrix operator +(const Matrix& M) const;
    Matrix operator -(const Matrix& M) const;

    Vector operator*(const Matrix & M) const;

    // Sub vectors
    Vector subVector(int start, int len) const;
    Vector subVector(int n0) const;

    // Set Vector
    void setSubVector(int start, const Vector& sub);
    void setSubVector(int start,int count, const Vector& sub);

    Vector arrayTimes(const Vector& v) const;
    Vector arrayDivide(const Vector& v) const;

    Vector crossProduct(const Vector& u) const;
    Matrix skew() const;
    Vector absVect() const;
    Vector devInv() const;

    Matrix matProduct(const Vector& u) const;
    Vector normalize() const;
    Vector signVect() const;
    Vector satVect() const;
    void saturatehWith(double limit);
    void removeDeadZone(double deadZone);

    Matrix diag() const;
    Matrix Vec2Mat() const;
    void printVec() const;
    void print() const;
    //void Add(Vector* x)

    // stat
    double mean() const;
    double var() const;

    bool anyGreatherThan0() const;
    bool anyLowerThan0() const;
};

//=================================================================
// inline functions
//=================================================================

inline int Vector::length() const {
    return m_length;
}

inline double* Vector::body() {
    return m_body;
}

inline double& Vector::at(int index) {
    assert(index >= 0);
    assert(index < m_length);

    return m_body[index];
}

inline double Vector::at(int index) const {
    assert(index >= 0);
    assert(index < m_length);

    return m_body[index];
}

inline double& Vector::operator()(int index) {
    return at(index);
}

inline double Vector::operator()(int index) const {
    return at(index);
}

//=================================================================
// Other Functions
//=================================================================

// common operators
Vector operator +(double r, const Vector& V);
Vector operator -(double r, const Vector& V);
Vector operator *(double r, const Vector& V);
Vector operator /(double r, const Vector& V);

#endif /* VECTOR_H */
