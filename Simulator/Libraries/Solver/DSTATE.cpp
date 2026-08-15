#include "DSTATE.h"

DiscreteState::DiscreteState(double ic) {
    value = ic;
}

void DiscreteState::setNext(double next) {
    this->next = next;
}

double DiscreteState::getValue() const {
    return value;
}

double DiscreteState::getNext() const {
    return next;
}

void DiscreteState::advance() {
    value = next;
}

void DiscreteState::setValue(double value) {
    this->value = value;
}
