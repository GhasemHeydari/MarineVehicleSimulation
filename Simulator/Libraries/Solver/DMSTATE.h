#ifndef DISCRETEMATRIXSTATE_H
#define DISCRETEMATRIXSTATE_H

#include "../Algebra/Matrix.h"

class DiscreteMatrixState
{
public:
    DiscreteMatrixState(const Matrix& ic);
    DiscreteMatrixState(int rows, int cols);

    // General Use
    void setNext(const Matrix& next);
    const Matrix& getNext() const;
    const Matrix& getValue() const;

    // Only for Solver
    void advance();
    void setValue(const Matrix& value);

private:
    Matrix value;
    Matrix next;
};

#endif // DISCRETEMATRIXSTATE_H
