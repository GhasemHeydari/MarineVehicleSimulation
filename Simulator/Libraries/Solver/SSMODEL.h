#ifndef SSMODEL_H
#define SSMODEL_H

#include "IOUTABLE.h"
#include "CSTATE.h"

class Vector;
class ContinuousState;
class DiscreteState;
class DiscreteVectorState;
class DiscreteMatrixState;

const int MaxStatesCount = 20;

class StateSpaceModel : public IOutputable
{
public:
    StateSpaceModel();
    virtual ~StateSpaceModel();
    virtual void output(SimTime &st) = 0;
    ContinuousState** continuousScalarStatesList;
    DiscreteState** discreteScalarStatesList;
    DiscreteVectorState** discreteVectorStatesList;
    DiscreteMatrixState** discreteMatrixStatesList;

    int continuousScalarStatesCount;
    int discreteScalarStatesCount;
    int discreteVectorStatesCount;
    int discreteMatrixStatesCount;

    void addState(ContinuousState* x);
    void addState(DiscreteState* x);
    void addState(DiscreteVectorState* x);
    void addState(DiscreteMatrixState* x);
    void addStatesOf(StateSpaceModel* subSystem);

    Vector getContinuousStatesValueVector();
    Vector getContinuousStatesDerivativeVector();

    void setContinuousStatesValueVector(const Vector& states) const;
    void setContinuousStatesDerivativeVector(const Vector& derivatives) const;
};

#endif //STATESPACEMODEL_H
