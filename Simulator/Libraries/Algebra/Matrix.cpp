#include <stdlib.h>
#include <math.h>

#include "Matrix.h"
#include "Vector.h"
#include "MATLAB.h"
#include "LUD.h"

Matrix::Matrix() :
    m_rows(0), m_cols(0), m_length(0), m_body(NULL)
{
}

Matrix::Matrix(int rows, int cols) :
    m_rows(rows), m_cols(cols), m_length(rows * cols), m_body(new double[m_length])
{
    for (int n = 0; n < m_length; n++) {
		at(n) = 0;
	}
}

Matrix::Matrix(int rows, int cols, double fillValue) :
    m_rows(rows), m_cols(cols), m_length(rows * cols), m_body(new double[m_length])
{
    for (int n = 0; n < m_length; n++) {
        at(n) = fillValue;
    }
}

Matrix::Matrix(int rows, int cols, const double* body) :
    m_rows(rows), m_cols(cols), m_length(rows * cols), m_body(new double[m_length])
{
    for (int n = 0; n < m_length; n++) {
        at(n) = body[n];
    }
}

Matrix::Matrix(const Matrix& M) :
    m_rows(M.m_rows), m_cols(M.m_cols), m_length(M.m_length), m_body(new double[m_length])
{
    for (int k = 0; k < m_length; k++) {
        m_body[k] = M(k);
    }
}

Matrix::~Matrix()
{
    delete[] m_body;
}
Matrix Matrix::creatFromQuat(const Vector& q){
    Matrix result(4,4);  double zero = 0;
    double one = 1;

    double twoI = q(0) + q(0);
    double twoJ = q(1) + q(1);
    double twoK = q(2) + q(2);

    double twoUI = q(3) * twoI;
    double twoUJ = q(3) * twoJ;
    double twoUK = q(3) * twoK;
    double twoII = q(0) * twoI;
    double twoIJ = q(0) * twoJ;
    double twoIK = q(0) * twoK;
    double twoJJ = q(1) * twoJ;
    double twoJK = q(1) * twoK;
    double twoKK = q(2) * twoK;

    result(0,0) = one - twoJJ - twoKK;
    result(1,0)= twoIJ - twoUK;
    result(2,0) = twoIK + twoUJ;
    result(3,0) = zero;

    result(0,1) = twoIJ + twoUK;
    result(1,1) = one - twoII - twoKK;
    result(2,1) = twoJK - twoUI;
    result(3,1) = zero;

    result(0,2) = twoIK - twoUJ;
    result(1,2) = twoJK + twoUI;
    result(2,2) = one - twoII - twoJJ;
    result(3,2) = zero;

    result(0,3) = zero;
    result(1,3)= zero;
    result(2,3)= zero;
    result(3,3) = one;
    return result;
}
bool Matrix::operator ==(const Matrix & M) const
{
    if (m_rows != M.m_rows || m_cols != M.m_cols) {
        return false;
    }
    for (int n = 0; n < m_length; n++) {
        if (at(n) != M(n)) {
            return false;
        }
    }
    return true;
}

bool Matrix::operator !=(const Matrix& M) const
{
	 return !((*this) == M);
}

Matrix& Matrix::operator =(double val)
{
    for (int n = 0; n < m_length; n++) {
        at(n) = val;
    }
    return *this;
}

Matrix& Matrix::operator =(const Matrix& rhs)
{
    if (this != &rhs) {
        if (m_length != rhs.m_length) {
            m_length = rhs.m_length;
            if (m_body != NULL) {
                delete m_body;
            }
            m_body = new double[m_length];
        }

        m_rows = rhs.m_rows;
        m_cols = rhs.m_cols;

        for (int n = 0; n < m_length; n++) {
            at(n) = rhs(n);
        }
    }
    return *this;
}

Matrix Matrix::operator-() const
{
    Matrix R(m_rows, m_cols);
    for (int n = 0; n < m_length; n++) {
        R(n) = -at(n);
    }
    return R;
}

Matrix Matrix::operator +(const Matrix& M) const
{
    assert(m_rows == M.m_rows);
    assert(m_cols == M.m_cols);

    Matrix r(m_rows, m_cols);
    for (int n = 0; n < m_length; n++) {
        r(n) = at(n) + M(n);
    }
    return r;
}

Matrix Matrix::operator -(const Matrix& M) const
{
    assert(m_rows == M.m_rows);
    assert(m_cols == M.m_cols);

    Matrix r(m_rows, m_cols);
    for (int n = 0; n < m_length; n++) {
        r(n) = at(n) - M(n);
    }
    return r;
}

void Matrix::operator +=(const Matrix& M)
{
    assert(m_rows == M.m_rows);
    assert(m_cols == M.m_cols);

    for (int n = 0; n < m_length; n++) {
        at(n) += M(n);
    }
}

void Matrix::operator -=(const Matrix& M)
{
    assert(m_rows == M.m_rows);
    assert(m_cols == M.m_cols);

    for (int n = 0; n < m_length; n++) {
        at(n) -= M(n);
    }
}

void Matrix::sumOf(const Matrix& A, const Matrix& B)
{
    assert(m_rows == A.m_rows);
    assert(m_cols == A.m_cols);
    assert(m_rows == B.m_rows);
    assert(m_cols == B.m_cols);

    for (int i = 0; i < m_length; i++) {
        at(i) = A(i) + B(i);
    }
}

void Matrix::diffOf(const Matrix& A, const Matrix& B)
{
    assert(m_rows == A.m_rows);
    assert(m_cols == A.m_cols);
    assert(m_rows == B.m_rows);
    assert(m_cols == B.m_cols);

    for (int i = 0; i < m_length; i++) {
        at(i) = A(i) - B(i);
    }
}

void Matrix::sumOf(const Matrix& A, double r)
{
    assert(m_rows == A.m_rows);
    assert(m_cols == A.m_cols);

    for (int i = 0; i < m_length; i++) {
        at(i) = A(i) + r;
    }
}

void Matrix::diffOf(const Matrix& A, double r)
{
    assert(m_rows == A.m_rows);
    assert(m_cols == A.m_cols);

    for (int i = 0; i < m_length; i++) {
        at(i) = A(i) - r;
    }
}

void Matrix::timesOf(const Matrix& A, double r)
{
    assert(m_rows == A.m_rows);
    assert(m_cols == A.m_cols);

    for (int i = 0; i < m_length; i++) {
        at(i) = A(i) * r;
    }
}

void Matrix::devideOf(const Matrix& A, double r)
{
    assert(m_rows == A.m_rows);
    assert(m_cols == A.m_cols);

    for (int i = 0; i < m_length; i++) {
        at(i) = A(i) / r;
    }
}

void Matrix::timesOf(const Matrix& A, const Matrix& B)
{
    assert(m_rows == A.m_rows && m_cols == B.m_cols && A.m_cols == B.m_rows);

    int i, j, k;
    int inner = A.cols();
    double s;
    for (i = 0; i < m_rows; i++) {
        for (j = 0; j < m_cols; j++) {
            s = 0;
            for (k = 0; k < inner; k++) {
                s += A(i, k) * B(k, j);
            }
            at(i, j) = s;
        }
    }
}

Matrix Matrix::operator *(const Matrix& M) const
{
    assert(m_cols == M.m_rows);

    Matrix R(m_rows, M.cols());
    int i, j, k;
    for (i = 0; i < R.m_rows; i++) {
        for (j = 0; j < R.m_cols; j++) {
            R(i, j) = 0;
            for (k = 0; k < m_cols; k++) {
                R(i, j) += at(i, k) * M(k, j);
            }
        }
    }

    return R;
}

Matrix Matrix::operator +(double val) const
{
    Matrix s(m_rows, m_cols);
    for (int n = 0; n < m_length; n++) {
        s(n) = at(n) + val;
    }
    return s;
}

Matrix Matrix::operator -(double val) const
{
    Matrix s(m_rows, m_cols);
    for (int n = 0; n < m_length; n++) {
        s(n) = at(n) - val;
    }
    return s;
}

Matrix Matrix::operator *(double val) const
{
    Matrix s(m_rows, m_cols);
    for (int n = 0; n < m_length; n++) {
        s(n) = at(n) * val;
    }
    return s;
}

Matrix Matrix::operator /(double val) const
{
    Matrix s(m_rows, m_cols);
    for (int n = 0; n < m_length; n++) {
        s(n) = at(n) / val;
    }
    return s;
}

Vector Matrix::operator *(const Vector & V) const
{

    assert(m_cols == V.length());

    Vector r(m_rows);
    for (int i = 0; i < m_rows; i++) {
        double s = 0.0;
        for (int k = 0; k < m_cols; k++) {
            s += at(i, k) * V(k);
        }
        r(i) = s;
    }
    return r;
}

void Matrix::operator +=(const Vector & V)
{
    assert(m_rows == V.length());

    for (int i = 0; i < m_rows; i++) {
        for (int j = 0; j < m_cols; j++) {
            at(i, j) += V(i);
        }
    }
}

void Matrix::operator -=(const Vector & V)
{
    assert(rows() == V.length());

    for (int i = 0; i < m_rows; i++) {
        for (int j = 0; j < m_cols; j++) {
            at(i, j) -= V(i);
        }
    }
}

Matrix Matrix::operator +(const Vector & V) const
{
    assert(rows() == V.length());

    Matrix R(m_rows, m_cols);
    for (int i = 0; i < m_rows; i++) {
        for (int j = 0; j < m_cols; j++) {
            R(i, j) = at(i, j) + V(i);
        }
    }
    return R;
}

Matrix Matrix::operator -(const Vector& V) const
{
    assert(rows() == V.length());

    Matrix R(m_rows, m_cols);
    for (int i = 0; i < m_rows; i++) {
        for (int j = 0; j < m_cols; j++) {
            R(i, j) = at(i, j) - V(i);
        }
    }
    return R;
}

// Elementwise Operators
Matrix Matrix::dotTimes(const Matrix& M) const
{
    assert(rows() == M.rows());
    assert(cols() == M.cols());

    Matrix R(m_rows, m_cols);
    for (int i = 0; i < m_length; i++) {
        R(i) = at(i) * M(i);
    }
    return R;
}

void Matrix::dotTimesEqual(const Matrix &M)
{
    assert(rows() == M.rows());
    assert(cols() == M.cols());

    for (int i = 0; i < m_length; i++) {
        at(i) *= M(i);
    }
}

double* Matrix::body()
{
    return m_body;
}

Matrix Matrix::copy() const
{
    Matrix C(m_rows, m_cols);
    for (int n = 0; n < m_length; n++) {
        C(n) = at(n);
    }
    return C;
}

Vector Matrix::colPacked() const
{
    Vector V(m_length);
    for (int j = 0; j < m_cols; j++) {
        for (int i = 0; i < m_rows; i++) {
            V(j * m_rows + i) = at(i, j);
        }
    }
    return V;
}

Vector Matrix::rowPacked() const
{
    Vector V(m_length);
    for (int n = 0; n < m_length; n++) {
        V(n) = at(n);
    }
    return V;
}

Matrix Matrix::getSubMatrix(int i0, int i1, int j0, int j1) const
{
    Matrix X(i1 - i0 + 1, j1 - j0 + 1);
    for (int i = i0; i <= i1; i++) {
        for (int j = j0; j <= j1; j++) {
            X(i - i0, j - j0) = at(i, j);
        }
    }
    return X;
}

Vector Matrix::getColumn(int j) const
{
    Vector V(m_rows);
    for (int i = 0; i < m_rows; i++) {
        V(i) = at(i, j);
    }
    return V;
}

Vector Matrix::getRow(int i) const
{
    Vector V(m_cols);
    for (int j = 0; j < m_cols; j++) {
        V(j) = at(i, j);
    }
    return V;
}

void Matrix::setColumn(int j, const Vector& V)
{
    assert(rows() == V.length());

    for (int i = 0; i < m_rows; i++) {
        at(i, j) = V(i);
    }
}

void Matrix::setRow(int i, const Vector& V)
{
    assert(cols() == V.length());

    for (int j = 0; j < m_cols; j++) {
        at(i, j) = V(j);
    }
}

Vector Matrix::diag() const
{
    int wLength = (m_rows < m_cols) ? m_rows : m_cols;
    Vector w(wLength);
    for (int i = 0; i < wLength; i++) {
        w(i) = at(i, i);
    }
    return w;
}

void Matrix::transposeOf(const Matrix& M)
{
    assert(rows() == M.cols());
    assert(cols() == M.rows());

    for (int i = 0; i < m_rows; i++) {
        for (int j = 0; j < m_cols; j++) {
            at(i, j) = M(j, i);
        }
    }
}

Matrix Matrix::transpose() const
{
    Matrix t(m_cols, m_rows);
    for (int i = 0; i < m_rows; i++) {
        for (int j = 0; j < m_cols; j++) {
            t(j, i) = at(i, j);
        }
    }
    return t;
}

Vector Matrix::unskew() const
{
    assert(rows() == 3);
    assert(cols() == 3);

    Vector a(3);
    a(0) = at(2, 1);
    a(1) = at(0, 2);
    a(2) = at(1, 0);

    return a;
}

void Matrix::skewOf(const Vector& v)
{
    assert(rows() == 3);
    assert(cols() == 3);
    assert(v.length() == 3);

    at(0, 0) = 0;
    at(0, 1) = -v(2);
    at(0, 2) = v(1);

    at(1, 0) = v(2);
    at(1, 1) = 0;
    at(1, 2) = -v(0);

    at(2, 0) = -v(1);
    at(2, 1) = v(0);
    at(2, 2) = 0;
}

Matrix Matrix::absMat() const
{
    Matrix t(m_rows, m_cols);
    for (int i = 0; i < m_rows; i++) {
        for (int j = 0; j < m_cols; j++) {
            t(i, j) = fabs(at(i, j));
        }
    }
    return t;
}

double Matrix::sum() const
{
    double s = 0;
    for (int i = 0; i < m_length; i++) {
        s += at(i);
    }
    return s;
}

double Matrix::sumAbs() const
{
    double s = 0;
    for (int i = 0; i < m_length; i++) {
        s += fabs(at(i));
    }
    return s;
}

double Matrix::trace() const
{
	 assert(m_cols == m_rows);

    double tr = 0.0;
    for (int j = 0; j < m_cols; j++) {
        tr += at(j, j);
    }
    return tr;
}

double Matrix::det() const
{
    return LUDecomposition(*this).det();
}

Matrix Matrix::inverse() const
{
    return LUDecomposition(*this).inv();
}

Matrix Matrix::solve(Matrix & B) const
{
    return LUDecomposition(*this).solve(B);
}

Vector Matrix::Mat2Vec() const
{
    Matrix B = *this;
    Vector Bvec = Vector(B.length());
    if (B.rows()==1){
        for (int i = 0; i < B.length(); i++){
            Bvec(i) = B(0,i);
        }
    }else if (B.cols()==1){
        for (int i = 0; i < B.length(); i++){
            Bvec(i) = B(i,0);
        }
    }

    return Bvec;
}

void Matrix::setSubMatrix(int i0, int j0, const Matrix& M)
{
    for (int i = 0; i < M.rows(); i++) {
        for (int j = 0; j < M.cols(); j++) {
            at(i + i0, j + j0) = M(i, j);
        }
    }
}

Matrix Matrix::repMat(int m, int n)
{
    Matrix reps(m * m_rows, n * m_cols);

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            reps.setSubMatrix(i * m_rows, j * m_cols, *this);
        }
    }

    return reps;
}

void Matrix::clear()
{
    for(int i = 0; i < length(); i++) {
        at(i) = 0.0;
    }
}

void Matrix::copyOf(const Vector& src, int i0, int j0)
{
    for (int i = 0; i < src.length(); i++) {
        at(i0 + i, j0) = src(i);
    }
}

void Matrix::copyOf(const Matrix& src)
{
    assert(src.rows() == rows());
    assert(src.cols() == cols());

    for (int i = 0; i < m_length; i++) {
        at(i) = src(i);
    }
}

void Matrix::copyOf(const Matrix& src, int i0, int j0)
{
    for (int i = 0; i < src.rows(); i++) {
        for (int j = 0; j < src.cols(); j++) {
            at(i0 + i, j0 + j) = src(i, j);
        }
    }
}

void Matrix::repeatOf(const Vector& src, int m, int n)
{
    assert(rows() == src.length() * m);
    assert(cols() == n);

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            copyOf(src, m * i, j);
        }
    }
}

void Matrix::shiftDown()
{
    for (int i = m_rows - 1; i > 0; i--) {
        for (int j = 0; j < m_cols; j++) {
			at(i, j) = at(i - 1, j);
		}
	}
}

void Matrix::shiftUp()
{
    for (int i = 0; i < m_rows - 1; i++) {
        for (int j = 0; j < m_cols; j++) {
			at(i, j) = at(i + 1, j);
		}
	}
}

void Matrix::shiftRight()
{
    for (int j = m_cols - 1; j > 0; j--) {
        for (int i = 0; i < m_rows; i++) {
			at(i, j) = at(i, j - 1);
		}
	}
}

void Matrix::shiftLeft()
{
    for (int j = 0; j < m_cols - 1; j++) {
        for (int i = 0; i < m_rows; i++) {
			at(i, j) = at(i, j + 1);
		}
	}
}

Vector Matrix::sumRows() const
{
    Vector s(m_cols, 0.0);
	sumRows(s);
	return s;
}

void Matrix::sumRows(Vector &s) const
{
    assert(cols() == s.length());

	s = 0;
    for (int i = 0; i < m_rows; i++) {
        for (int j = 0; j < m_cols; j++) {
			s(j) += at(i, j);
		}
	}
}

void Matrix::sum2Rows(Vector &s2) const
{
    assert(cols() == s2.length());

	s2 = 0;
    for (int i = 0; i < m_rows; i++) {
        for (int j = 0; j < m_cols; j++) {
			s2(j) += sqr(at(i, j));
		}
	}
}

void Matrix::meanRows(Vector &m) const
{
    assert(cols() == m.length());

	sumRows(m);
    m /= m_rows;
}

void Matrix::varRows(Vector &s) const
{
    assert(cols() == s.length());

    Vector s2(cols());
	sum2Rows(s2);
    s2 /= s2.length();

    Vector m(cols());
	meanRows(m);
	m.sqrInPlase();

	s.sumOf(s2, m);
}
Matrix Matrix::CatV(const Vector & v){
	Matrix m(m_rows+1, m_cols);
    m.copyOf(Matrix(m_rows,m_cols,m_body));
	m.setRow(m_rows+1,v);
	return m;
}
Matrix Matrix::CatH(const Vector & v){
    Matrix m(m_rows, m_cols+1);
//    m.copyOf(Matrix(m_rows,m_cols,m_body));
//    m.setColumn(m_cols+1,v);

    for (int i = 0; i < m_rows; i++){
        int j;
        for (j = 0; j < m_cols; j++){
            double value = Matrix(m_rows,m_cols,m_body)(i, j);
            m(i, j) = value;
        }
        m(i, j) = v(i);
    }

	return m;
}
