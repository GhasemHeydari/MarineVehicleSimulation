#include "CSTATE.h"

ContinuousState::ContinuousState(double ic) {
	value = ic;
}

void ContinuousState::setDerivative(double derivative) {
	this->derivative = derivative;
}

double ContinuousState::getValue() {
	return value;
}

double ContinuousState::getDerivative() {
	return derivative;
}

void ContinuousState::setValue(double value) {
	this->value = value;
}
