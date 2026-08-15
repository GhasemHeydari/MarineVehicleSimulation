#include "SSMODEL.h"
#include "CSTATE.h"
#include "DSTATE.h"
#include "DVSTATE.h"
#include "DMSTATE.h"

StateSpaceModel::StateSpaceModel() {
    continuousScalarStatesList = new ContinuousState*[MaxStatesCount];
    discreteScalarStatesList = new DiscreteState*[MaxStatesCount];
    discreteVectorStatesList = new DiscreteVectorState*[MaxStatesCount];
    discreteMatrixStatesList = new DiscreteMatrixState*[MaxStatesCount];

    continuousScalarStatesCount = 0;
    discreteScalarStatesCount = 0;
    discreteVectorStatesCount = 0;
    discreteMatrixStatesCount = 0;
}

StateSpaceModel::~StateSpaceModel() {
    delete[] continuousScalarStatesList;
    delete[] discreteScalarStatesList;
    delete[] discreteVectorStatesList;
    delete[] discreteMatrixStatesList;
}
//void StateSpaceModel::output(const SimTime &st){

//}

void StateSpaceModel::addState(ContinuousState* x) {
    continuousScalarStatesList[continuousScalarStatesCount++] = x;
}

void StateSpaceModel::addState(DiscreteState *x) {
    discreteScalarStatesList[discreteScalarStatesCount++] = x;
}

void StateSpaceModel::addState(DiscreteVectorState *x) {
    discreteVectorStatesList[discreteVectorStatesCount++] = x;
}

void StateSpaceModel::addState(DiscreteMatrixState *x) {
    discreteMatrixStatesList[discreteMatrixStatesCount++] = x;
}

void StateSpaceModel::addStatesOf(StateSpaceModel* subSystem) {
    int i;
    for (i = 0; i < subSystem->continuousScalarStatesCount; i++) {
        addState(subSystem->continuousScalarStatesList[i]);
    }

    for (i = 0; i < subSystem->discreteScalarStatesCount; i++) {
        addState(subSystem->discreteScalarStatesList[i]);
    }

    for (i = 0; i < subSystem->discreteVectorStatesCount; i++) {
        addState(subSystem->discreteVectorStatesList[i]);
    }

    for (i = 0; i < subSystem->discreteMatrixStatesCount; i++) {
        addState(subSystem->discreteMatrixStatesList[i]);
    }
}

Vector StateSpaceModel::getContinuousStatesValueVector()
{
    Vector statesVector(continuousScalarStatesCount);
    for(int i = 0; i < continuousScalarStatesCount; i++){
        statesVector(i) = continuousScalarStatesList[i]->getValue();
    }
    return statesVector;
}

Vector StateSpaceModel::getContinuousStatesDerivativeVector()
{
    Vector statesDerivative(continuousScalarStatesCount);
    for(int i = 0; i < continuousScalarStatesCount; i++){
        statesDerivative(i) = continuousScalarStatesList[i]->getDerivative();
    }
    return statesDerivative;
}

void StateSpaceModel::setContinuousStatesValueVector(const Vector& states) const
{
    for(int i = 0; i < continuousScalarStatesCount; i++){
        continuousScalarStatesList[i]->setValue(states(i));
    }
}

void StateSpaceModel::setContinuousStatesDerivativeVector(const Vector& derivatives)const
{
    for(int i = 0; i < continuousScalarStatesCount; i++){
        continuousScalarStatesList[i]->setDerivative(derivatives(i));
    }
}
