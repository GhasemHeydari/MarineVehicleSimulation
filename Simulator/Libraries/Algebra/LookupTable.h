#ifndef LOOKUPTABLE_H
#define LOOKUPTABLE_H

#include <stdio.h>
#include <iostream>
#include <vector>

#include "../../Libraries/Algebra/Matrix.h"
#include "../../Libraries/Algebra/Vector.h"

using namespace std;

class LookupTable
{
public:
    LookupTable(char *fileName);
    Vector evaluate(double entry1, double entry2);

private:
    Vector findIndices(double entry1, double entry2);

private:
    Matrix lookupTable;
    int rows;
    int columns;
    int numberOfElements;
};

#endif // LOOKUPTABLE_H
