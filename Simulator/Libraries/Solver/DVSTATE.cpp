#include "DVSTATE.h"

DiscreteVectorState::DiscreteVectorState(const Vector& ic)
{
    value = ic;
}

DiscreteVectorState::DiscreteVectorState(int length) {
    value = Vector(length);
}

void DiscreteVectorState::setNext(const Vector& next) {
    this->next = next;
}

const Vector& DiscreteVectorState::getValue() const {
    return value;
}

double DiscreteVectorState::getValue(int i) const
{
    return value(i);
}

const Vector& DiscreteVectorState::getNext() const {
    return next;
}

void DiscreteVectorState::advance() {
    value = next;
}

void DiscreteVectorState::setValue(const Vector& value) {
    this->value = value;
}

void DiscreteVectorState::setValue(int i, double value)
{
    this->value(i) = value;
}
