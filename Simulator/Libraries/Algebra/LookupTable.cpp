#include "LookupTable.h"

LookupTable::LookupTable(char* fileName)
{
    FILE *lookupTableFile = fopen(fileName,"r");

    rows             = 0;
    numberOfElements = 0;
    while (!feof(lookupTableFile))
    {
        char c = fgetc(lookupTableFile);

        if (c == 44){ // identifies comma character (ascii code 44)
            numberOfElements++;
        }

        if (c == 10){ // identifies next line character (ascii code 10)
            rows++;
            numberOfElements++;
        }
    }
    assert(numberOfElements % rows == 0);
    columns = numberOfElements/rows;
    rewind(lookupTableFile);

    lookupTable = Matrix(rows,columns);
    for (int rowNumber = 0; rowNumber < rows; rowNumber++){
        for (int columnNumber = 0; columnNumber < columns - 1; columnNumber++){
            fscanf(lookupTableFile, "%lf , ", &lookupTable(rowNumber,columnNumber));
        }
        fscanf(lookupTableFile, "%lf\n", &lookupTable(rowNumber,columns-1));
    }

    fclose(lookupTableFile);
}

Vector LookupTable::evaluate(double entry1, double entry2)
{
    Vector indices;
    indices     = findIndices(entry1, entry2);
    double x1   = lookupTable(indices(0),0);
    double x2   = lookupTable(indices(2),0);
    double y1   = lookupTable(indices(0),1);
    double y2   = lookupTable(indices(1),1);

    // Interpolation calculations: reference en.wikipedia.org/wiki/Bilinear_interpolation
    Vector output = Vector(columns-2);
    Matrix F = Matrix(2,2,0.0);
    Vector X = Vector(2,0.0);
    Vector Y = Vector(2,0.0);
    double k = 1/(x2-x1)/(y2-y1);
    for (int i = 0; i < columns-2; i++ ){
        F(0,0)  = lookupTable(indices(0), i+2);
        F(0,1)  = lookupTable(indices(1), i+2);
        F(1,0)  = lookupTable(indices(2), i+2);
        F(1,1)  = lookupTable(indices(3), i+2);
        X(0)    = x2 - entry1;
        X(1)    = entry1 - x1;
        Y(0)    = y2 - entry2;
        Y(1)    = entry2 - y1;

        output(i) = k * ( X(0)*(F(0,0)*Y(0) + F(0,1)*Y(1)) + X(1)*(F(1,0)*Y(0) + F(1,1)*Y(1)) );
    }

    return output;
}

Vector LookupTable::findIndices(double entry1, double entry2)
{
    int row1, row2, row3, row4;

    // Checking if the entries are within table bounds
    assert(entry1 >= lookupTable(0,0) && entry1 <= lookupTable(lookupTable.rows()-1,0));
    assert(entry2 >= lookupTable(0,1) && entry2 <= lookupTable(lookupTable.rows()-1,1));

    // Finding the neighbours of entry point
    int row = 0;
    while (lookupTable(row,0) <= entry1 && row < lookupTable.rows()-1)
        row++;

    bool flagLastRowEntry = (entry1 == lookupTable(lookupTable.rows()-1,0));

    if (!flagLastRowEntry){
        while (lookupTable(row-1,1) > entry2 || lookupTable(row,1) < entry2)
            row--;

        row1 = row - 1;
        row2 = row;

        row++;
        while (lookupTable(row,1) > entry2 || lookupTable(row+1,1) < entry2)
            row++;

        row3 = row;
        row4 = row + 1;
    }else{
        while (lookupTable(row-1,1) > entry2 || lookupTable(row,1) < entry2)
            row--;

        row3 = row - 1;
        row4 = row;

        row--;
        while (lookupTable(row-1,1) > entry2 || lookupTable(row,1) < entry2)
            row--;
        row1 = row - 1;
        row2 = row;
    }

    Vector indices = Vector(4);
    indices(0) = row1;
    indices(1) = row2;
    indices(2) = row3;
    indices(3) = row4;

    return indices;
}
