#include "SOLVER.h"
#include "SOLVERS/EULER.h"
#include "SOLVERS/HEUN.h"
#include "SOLVERS/BGSHP.h"
#include "SOLVERS/RK4.h"
#include "../Time/SIMTIME.h"
#include "SSMODEL.h"
#include "DSTATE.h"
#include "DVSTATE.h"
#include "DMSTATE.h"
#include <stdio.h>
Solver::Solver(StateSpaceModel *model) {
    this->model = model;
}

Solver::~Solver()
{

}

void Solver::step(SimTime &st) {
    st.setReal(true);
    model->output(st);

    integrate(st);
    int i;

    for(i = 0; i < model->discreteScalarStatesCount; i++) {
        model->discreteScalarStatesList[i]->advance();
    }

    for(i = 0; i < model->discreteVectorStatesCount; i++) {
        model->discreteVectorStatesList[i]->advance();
    }

    for(i = 0; i < model->discreteMatrixStatesCount; i++) {
        model->discreteMatrixStatesList[i]->advance();
    }
    st.advance();
}

Solver* Solver::create(SolverType type, StateSpaceModel *model)
{
    switch(type) {
    case ODE1_Euler:
        return new Euler(model);
        break;
    case ODE2_Heun:
//        return new Euler(model);
    case ODE3_BogackiShampine:
//        return new BogackiShampine(model);
    case ODE4_RungeKutta:
        return new RungeKutta4(model);
    }
    return 0;
}
