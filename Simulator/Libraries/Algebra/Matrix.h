/*
 * Matrix.h
 *
 *  Created on: Aug 31, 2010
 *      Author: A.Khaleghi
 */

#ifndef MATRIX_H
#define MATRIX_H

#include <assert.h>

class Vector;

class Matrix {
private:
    int m_rows;
    int m_cols;
    int m_length;
    double* m_body;

public:
	Matrix();
    Matrix(int rows, int cols);
    Matrix(int rows, int cols, double fillValue);
    Matrix(int rows, int cols, const double* body);
	Matrix(const Matrix& M);
	static Matrix creatFromQuat(const Vector& q);
	~Matrix();

	// utility functions
    int rows() const;
    int cols() const;
    int length() const;
    double* body();

    // 1D get/set operators
    double operator()(int k) const;
    double& operator()(int k);

    // 2D get/set operator
	double operator()(int i, int j) const;
    double& operator()(int i, int j);

	// ats
	double& at(int k);
	double at(int k) const;
	double& at(int i, int j);
	double at(int i, int j) const;

	// Assignment
	Matrix& operator =(const Matrix & rhs);
	Matrix& operator =(double val);

	// conditions operator
	bool operator ==(const Matrix & M) const;
	bool operator !=(const Matrix & M) const;

	// uminus operator
	Matrix operator-() const;

	// matrix operators
	Matrix operator +(const Matrix & M) const;
	Matrix operator -(const Matrix & M) const;
	Matrix operator *(const Matrix & M) const;
	Matrix operator /(const Matrix & M) const;

	void operator +=(const Matrix & M);
	void operator -=(const Matrix & M);
	void operator *=(const Matrix & M);
	void operator /=(const Matrix & M);
	void operator +=(const Vector & V);
	void operator -=(const Vector & V);
	void dotTimesEqual(const Matrix &M);

    void skewOf(const Vector& v);
    void transposeOf(const Matrix& M);
    void sumOf(const Matrix& A, const Matrix& B);
    void diffOf(const Matrix& A, const Matrix& B);
    void timesOf(const Matrix& A, const Matrix& B);

    void sumOf(const Matrix& A, double r);
    void diffOf(const Matrix& A, double r);
    void timesOf(const Matrix& A, double r);
    void devideOf(const Matrix& A, double r);

	Matrix operator +(const Vector & V) const;
	Matrix operator -(const Vector & V) const;

	// element wise operation
	Matrix dotTimes(const Matrix& M) const;

	// Vector and Matrix times operator
	Vector operator *(const Vector & V) const;

	Matrix operator +(double val) const;
	Matrix operator -(double val) const;
	Matrix operator *(double val) const;
	Matrix operator /(double val) const;

    // range functions
	Matrix copy() const;
    Vector colPacked() const;
    Vector rowPacked() const;

    Matrix getSubMatrix(int i0, int i1, int j0, int j1) const;
    void setSubMatrix(int i0, int j0, const Matrix& M);

	Vector getColumn(int j) const;
    void setColumn(int j, const Vector& V);

    Vector getRow(int i) const;
	void setRow(int i, const Vector& V);

    Matrix repMat(int m, int n);

    // In place functions
    void clear();

	// math functions
	double trace() const;
	double det() const;
	Matrix inverse() const;
	Matrix eig() const;
	Matrix transpose() const;
	Matrix solve(Matrix& B) const;
    Vector Mat2Vec() const;
	Vector diag() const;
	Matrix absMat() const;
    double sum() const;
    double sumAbs() const;
    Vector unskew() const;

    void copyOf(const Matrix& src);
    void copyOf(const Matrix& src, int i0, int j0);
    void copyOf(const Vector& src, int i0, int j0);

	// Extends
    void repeatOf(const Vector& V, int m, int n);
    void repeatOf(const Matrix& M, int m, int n);
    Matrix CatH(const Vector & v);
    Matrix CatV(const Vector & v);
	void shiftDown();
	void shiftUp();
	void shiftRight();
	void shiftLeft();

	void sumRows(Vector& s) const;
	void sum2Rows(Vector& s2) const;
	void meanRows(Vector& m) const;
	void varRows(Vector& s) const;

	Vector sumRows() const;
};

//=================================================================
// inline functions
//=================================================================

inline int Matrix::rows() const {
    return m_rows;
}

inline int Matrix::cols() const {
    return m_cols;
}

inline int Matrix::length() const {
    return m_length;
}

inline double& Matrix::at(int n) {
    assert(n >= 0);
    assert(n < m_length);

    return m_body[n];
}

inline double Matrix::at(int n) const {
    assert(n >= 0);
    assert(n < m_length);

    return m_body[n];
}

inline double& Matrix::at(int i, int j) {
    assert(i >= 0);
    assert(i < m_rows);
    assert(j >= 0);
    assert(j < m_cols);

    return m_body[m_cols * i + j];
}

inline double Matrix::at(int i, int j) const {
    assert(i >= 0);
    assert(i < m_rows);
    assert(j >= 0);
    assert(j < m_cols);

    return m_body[m_cols * i + j];
}

inline double& Matrix::operator()(int n) {
	return at(n);
}

inline double Matrix::operator()(int n) const {
	return at(n);
}

inline double& Matrix::operator()(int i, int j) {
	return at(i, j);
}

inline double Matrix::operator()(int i, int j) const {
	return at(i, j);
}

inline Matrix operator +(double r, const Matrix& M) {
	return M + r;
}

inline Matrix operator -(double r, const Matrix& M) {
	return -M + r;
}

inline Matrix operator *(double r, const Matrix& M) {
	return M * r;
}

#endif /* MATRIX_H */
