#include "PICNTRLR.h"

PiController::PiController(double proportionalFactor, double integralFactor, double initialCondition)
{
    this->proportionalFactor = proportionalFactor;
    this->integralFactor = integralFactor;
    this->useOutputSaturation = false;
    PiOut = 0;
    bckCalc = 0;
    saturationLimit = 1e100;

    x.setValue(initialCondition);
    addState(&x);
}

PiController::~PiController()
{

}

void PiController::output(const SimTime&) {
    PiOut = x.getValue() + proportionalFactor * u;
    y = saturate(PiOut, saturationLimit);
    bckCalc = backCalculationCoefficient * (y - PiOut);
    x.setDerivative(integralFactor * u + bckCalc);
}

void PiController::setU(double u) {
    this->u = u;
}

double PiController::getY() const {
    return y;
}

void PiController::enableOutputSaturation(bool enable) {
    this->useOutputSaturation = enable;
}

void PiController::setSaturationLimit(double limit) {
    this->saturationLimit = limit;
}

void PiController::setBackCalculationCoefficient(double Kb) {
    this->backCalculationCoefficient = Kb;
}
