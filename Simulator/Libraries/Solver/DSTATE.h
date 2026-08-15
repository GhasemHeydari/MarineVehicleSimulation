#ifndef DISCRETESTATE_H
#define DISCRETESTATE_H

class DiscreteState
{
public:
    DiscreteState(double ic = 0);

    // General Use
    void setNext(double next);
    double getNext() const;
    double getValue() const;

    // Only for Solver
    void advance();
    void setValue(double value);

private:
    double value;
    double next;
};

#endif // DISCRETESTATE_H
