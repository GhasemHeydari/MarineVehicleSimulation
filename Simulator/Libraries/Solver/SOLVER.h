#ifndef SOLVER_H
#define SOLVER_H

class SimTime;
class StateSpaceModel;
class Solver;

enum SolverType {
    ODE1_Euler,
    ODE2_Heun,
    ODE3_BogackiShampine,
    ODE4_RungeKutta
};

class Solver
{
public:
    Solver(StateSpaceModel* model);
    virtual ~Solver();

    void step(SimTime& st);

protected:
    virtual void integrate(SimTime& st) = 0;

protected:
    StateSpaceModel* model;

public:
    static Solver* create(SolverType type, StateSpaceModel* model);
};

#endif // SOLVER_H
