#include "DMSTATE.h"

DiscreteMatrixState::DiscreteMatrixState(const Matrix& ic)
{
    value = ic;
}

DiscreteMatrixState::DiscreteMatrixState(int rows, int cols) {
    value = Matrix(rows, cols);
}

void DiscreteMatrixState::setNext(const Matrix& next) {
    this->next = next;
}

const Matrix& DiscreteMatrixState::getValue() const {
    return value;
}

const Matrix& DiscreteMatrixState::getNext() const {
    return next;
}

void DiscreteMatrixState::advance() {
    value = next;
}

void DiscreteMatrixState::setValue(const Matrix& value) {
    this->value = value;
}
