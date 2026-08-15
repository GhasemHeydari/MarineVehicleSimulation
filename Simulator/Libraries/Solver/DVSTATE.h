#ifndef DISCRETEVECTORSTATE_H
#define DISCRETEVECTORSTATE_H

#include "../Algebra/Vector.h"

class DiscreteVectorState
{
public:
    DiscreteVectorState(const Vector& ic);
    DiscreteVectorState(int length);

    // General Use
    void setNext(const Vector& next);
    const Vector& getNext() const;
    const Vector& getValue() const;
    double getValue(int i) const;

    // Only for Solver
    void advance();
    void setValue(const Vector& value);
    void setValue(int i, double value);

private:
    Vector value;
    Vector next;
};

#endif // DISCRETEVECTORSTATE_H
