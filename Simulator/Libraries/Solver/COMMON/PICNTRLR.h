#ifndef PICONTROLLER_H
#define PICONTROLLER_H

#include "../SSMODEL.h"
#include "../CSTATE.h"
#include "../../Algebra/MATLAB.h"

class PiController : public StateSpaceModel
{
public:
    PiController(double proportionalFactor, double integralFactor, double initialCondition = 0.0);
    virtual ~PiController();

    void output(const SimTime&);

    void setU(double u);
    double getY() const;

    void enableOutputSaturation(bool enable);
    void setSaturationLimit(double limit);
    void setBackCalculationCoefficient(double Kb);

private:
    double y;
    double u;
	ContinuousState x;

    double proportionalFactor;
    double integralFactor;

    bool useOutputSaturation;
    double saturationLimit;
    double backCalculationCoefficient;

    double PiOut;
    double bckCalc;
};

#endif // PICONTROLLER_H
