#ifndef CONTINUOUSSTATE_H
#define CONTINUOUSSTATE_H

class ContinuousState
{
public:
	ContinuousState(double ic = 0);

	// General Use
	void setDerivative(double derivative);
	double getDerivative();
	double getValue();

	// Only for Solver
	void setValue(double value);

private:
	double value;
	double derivative;
};

#endif //CONTINUOUSSTATE_H
