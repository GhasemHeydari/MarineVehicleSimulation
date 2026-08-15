#include "Matrix.h"

 FP inverseMatrix[9][18];

void MatrixZeros(uint8_t numberOfRows, uint8_t numberOfColumns, FP matrix[numberOfRows][numberOfColumns])
{
    uint8_t row;
    for (row = 0; row < numberOfRows; row++) {
        uint8_t col;
        for (col = 0; col < numberOfColumns; col++) {
            matrix[row][col] = 0.0; } }
}

void MatrixFill(uint8_t numberOfRows, uint8_t numberOfColumns,FP fillValue , FP matrix[numberOfRows][numberOfColumns])
{
    uint8_t row;
    for (row = 0; row < numberOfRows; row++) {
        uint8_t col;
        for (col = 0; col < numberOfColumns; col++) {
            matrix[row][col] = fillValue; } }
}

void MatrixNAN(uint8_t numberOfRows, uint8_t numberOfColumns, FP matrix[numberOfRows][numberOfColumns])
{
    uint8_t row;
    for (row = 0; row < numberOfRows; row++) {
        uint8_t col;
        for (col = 0; col < numberOfColumns; col++) {
            matrix[row][col] = NAN; } }
}

void MatrixIdentity(uint8_t sizeOfMatrix, FP matrix[sizeOfMatrix][sizeOfMatrix])
{
    MatrixZeros(sizeOfMatrix, sizeOfMatrix, matrix);
    uint8_t i;
    for (i = 0; i < sizeOfMatrix; i++) {
        matrix[i][i] = 1.0; }
}

void MatrixDiagonalNumber(uint8_t sizeOfMatrix, FP fillValue, FP matrix[sizeOfMatrix][sizeOfMatrix])
{
    MatrixZeros(sizeOfMatrix, sizeOfMatrix, matrix);
    uint8_t i;
    for (i = 0; i < sizeOfMatrix; i++) {
        matrix[i][i] = fillValue; }
}

void MatrixDiagonalVector(uint8_t sizeOfMatrix, const FP fillValues[sizeOfMatrix], FP matrix[sizeOfMatrix][sizeOfMatrix])
{
    MatrixZeros(sizeOfMatrix, sizeOfMatrix, matrix);
    uint8_t i;
    for (i = 0; i < sizeOfMatrix; i++) {
        matrix[i][i] = fillValues[i]; }
}

void MatrixSumOfRows(uint8_t numberOfRows, uint8_t numberOfColumns, FP matrix[numberOfRows][numberOfColumns], FP sum[numberOfRows])

{
    uint8_t row;
    for (row = 0; row < numberOfRows; row++){
        sum[row] = 0;
        uint8_t column;
        for (column = 0; column < numberOfColumns; column++){
            sum[row] += matrix[row][column];
        }
    }
}

void MatrixSumOfColumns(uint8_t numberOfRows, uint8_t numberOfColumns, FP matrix[numberOfRows][numberOfColumns], FP sum[numberOfColumns])
{
    uint8_t column;
    for (column = 0; column < numberOfColumns; column++){
        sum[column] = 0;
        uint8_t row;
        for (row = 0; row < numberOfRows; row++){
            sum[column] += matrix[row][column];
        }
    }
}

FP MatrixSumOfElements(uint8_t numberOfRows, uint8_t numberOfColumns, FP matrix[numberOfRows][numberOfColumns])
{
    FP sum = 0;
    uint8_t column;
    for (column = 0; column < numberOfColumns; column++){
        uint8_t row;
        for (row = 0; row < numberOfRows; row++){
            sum += matrix[row][column];
        }
    }

    return sum;
}

void MatrixMeanOfRows(uint8_t numberOfRows, uint8_t numberOfColumns, FP matrix[numberOfRows][numberOfColumns], FP mean[numberOfRows])
{
    FP sumRows[numberOfRows];
    MatrixSumOfRows(numberOfRows, numberOfColumns, matrix, sumRows);

    uint8_t row;
    for (row = 0; row < numberOfRows; row++) {
        mean[row] = sumRows[row] / numberOfColumns; }
}

void MatrixMeanOfColumns(uint8_t numberOfRows, uint8_t numberOfColumns, FP matrix[numberOfRows][numberOfColumns], FP mean[numberOfColumns])
{
    FP sumColumns[numberOfColumns];
    MatrixSumOfColumns(numberOfRows, numberOfColumns, matrix, sumColumns);

    uint8_t column;
    for (column = 0; column < numberOfColumns; column++) {
        mean[column] = sumColumns[column] / numberOfRows; }
}

FP MatrixMeanOfElements(uint8_t numberOfRows, uint8_t numberOfColumns, FP matrix[numberOfRows][numberOfColumns])
{
    FP mean = 0;
    mean = MatrixSumOfElements(numberOfRows, numberOfColumns, matrix) / numberOfRows / numberOfColumns;

    return mean;
}

FP MatrixNormL2(uint8_t numberOfRows, uint8_t numberOfColumns, FP matrix[numberOfRows][numberOfColumns])
{
    FP normL2 = 0;
    uint8_t row;
    uint8_t col;

    for (row = 0; row < numberOfRows; row++){
        for (col = 0; col < numberOfColumns; col++){
            normL2 += matrix[row][col] * matrix[row][col];
        }
    }
    normL2 = Sqrt(normL2);

    return normL2;
}

void MatrixMultiplier(uint8_t rowsOfMatrix1, uint8_t columnsAndRowsOfMatrix1AndMatrix2, uint8_t columnsOfMatrix2, const FP matrix1[rowsOfMatrix1][columnsAndRowsOfMatrix1AndMatrix2], const FP matrix2[columnsAndRowsOfMatrix1AndMatrix2][columnsOfMatrix2], FP outputMatrix[rowsOfMatrix1][columnsOfMatrix2])
{
    uint8_t row, col, i;
    for (row = 0; row < rowsOfMatrix1; row++) {
        for (col = 0; col < columnsOfMatrix2; col++) {
            FP sum = 0;
            for (i = 0; i < columnsAndRowsOfMatrix1AndMatrix2; i++) {
                sum += matrix1[row][i] * matrix2[i][col];
            }
            outputMatrix[row][col] = sum;
        }
    }
}

void MatrixToVectorMultiplier(uint8_t rowsOfMatrix, uint8_t rowsOfVectorAndColumnsOfMatrix, const FP matrix[rowsOfMatrix][rowsOfVectorAndColumnsOfMatrix], const FP vector[rowsOfVectorAndColumnsOfMatrix], FP outputVector[rowsOfMatrix])
{
    uint8_t row;
    for (row = 0; row < rowsOfMatrix; row++){
        outputVector[row] = 0;
        uint8_t col;
        for (col = 0; col < rowsOfVectorAndColumnsOfMatrix; col++) {
            outputVector[row] += matrix[row][col] * vector[col]; }
    }
}

void MatrixInverse(uint8_t sizeOfMatrix, const FP matrix[sizeOfMatrix][sizeOfMatrix], FP inverse[sizeOfMatrix][sizeOfMatrix])
{
//    FP A[10][2*10]; // Augmented Matrix: [M I]
//    FP A[sizeOfMatrix][2*sizeOfMatrix]; // Augmented Matrix: [M I]
    int i;

    uint8_t row;
    for (row = 0; row < sizeOfMatrix; row++) {
        uint8_t col;
        for(col = 0; col < sizeOfMatrix; col++){
            inverseMatrix[row][col] = matrix[row][col];
            if (row == col) {
                inverseMatrix[row][col + sizeOfMatrix] = 1.0;
            } else {
                inverseMatrix[row][col + sizeOfMatrix] = 0.0; }
        } }

    // Gauss-Jordan method for matrix inversion
    FP c;
    uint8_t col;
    for (col = 0; col < sizeOfMatrix; col++) {
        for(row = 0; row < sizeOfMatrix; row++) {
            if (row != col){
                c = inverseMatrix[row][col] / inverseMatrix[col][col];
                uint8_t colA;
                for (colA = 0; colA < 2*sizeOfMatrix; colA++) {
                    inverseMatrix[row][colA] -= c * inverseMatrix[col][colA]; }
            } } }

    for(row = 0; row < sizeOfMatrix; row++) {
        for (col = 0; col < sizeOfMatrix; col++) {
            inverse[row][col] = inverseMatrix[row][col + sizeOfMatrix] / inverseMatrix[row][row]; } }

}

void MatrixEqual(uint8_t rowsOfMatrix, uint8_t columnsOfMatrix, const FP matrix[rowsOfMatrix][columnsOfMatrix], FP outputMatrix[rowsOfMatrix][columnsOfMatrix])
{
    uint8_t row;
    for(row = 0; row < rowsOfMatrix; row++) {
        uint8_t col;
        for (col = 0; col < columnsOfMatrix; col++) {
            outputMatrix[row][col] = matrix[row][col]; } }
}

void MatrixTranspose(uint8_t rowsOfMatrix, uint8_t columnsOfMatrix, FP matrix[rowsOfMatrix][columnsOfMatrix], FP matrixTranspose[columnsOfMatrix][rowsOfMatrix])
{
    uint8_t row;
    for(row = 0; row < columnsOfMatrix; row++) {
        uint8_t col;
        for (col = 0; col < rowsOfMatrix; col++) {
            matrixTranspose[row][col] = matrix[col][row]; } }
}

void MatrixSum(uint8_t rowsOfMatrix, uint8_t columnsOfMatrix, FP matrix1[rowsOfMatrix][columnsOfMatrix], FP matrix2[rowsOfMatrix][columnsOfMatrix], FP outputMatrix[rowsOfMatrix][columnsOfMatrix]){
    int i;
    for(i =0; i < rowsOfMatrix; i++){
        int j;
        for(j =0; j < columnsOfMatrix; j++){
            outputMatrix[i][j] = matrix1[i][j] + matrix2[i][j];
        }
    }
}

void MatrixThreeSum(uint8_t rowsOfMatrix, uint8_t columnsOfMatrix, FP matrix1[rowsOfMatrix][columnsOfMatrix], FP matrix2[rowsOfMatrix][columnsOfMatrix], FP matrix3[rowsOfMatrix][columnsOfMatrix], FP outputMatrix[rowsOfMatrix][columnsOfMatrix]){
    int i;
    for(i =0; i < rowsOfMatrix; i++){
        int j;
        for(j =0; j < columnsOfMatrix; j++){
            outputMatrix[i][j] = matrix1[i][j] + matrix2[i][j] + matrix3[i][j];
        }
    }
}

void MatrixSubtract(uint8_t rowsOfMatrix, uint8_t columnsOfMatrix, FP matrix1[rowsOfMatrix][columnsOfMatrix], FP matrix2[rowsOfMatrix][columnsOfMatrix], FP outputMatrix[rowsOfMatrix][columnsOfMatrix]){
    int i;
    for(i =0; i < rowsOfMatrix; i++){
        int j;
        for(j =0; j < columnsOfMatrix; j++){
            outputMatrix[i][j] = matrix1[i][j] - matrix2[i][j];
        }
    }
}

void MatrixScale(uint8_t rowsOfMatrix, uint8_t columnsOfMatrix, FP ScaleNumber, const FP inputmatrix[rowsOfMatrix][columnsOfMatrix], FP outputMatrix[rowsOfMatrix][columnsOfMatrix]){
    int i;
    for(i =0; i<rowsOfMatrix; i++){
        int j;
        for(j =0; j<columnsOfMatrix; j++){
            outputMatrix[i][j] = ScaleNumber*inputmatrix[i][j];
        }
    }
}

void GetSubMatrix(uint8_t rowsOfMatrix, uint8_t columnsOfMatrix, uint8_t startRow, uint8_t startColumn, uint8_t rowsOfSubMatrix, uint8_t columnsOfSubMatrix,
                  FP matrix[rowsOfMatrix][columnsOfMatrix], FP outputSubMatrix[rowsOfSubMatrix][columnsOfSubMatrix])
{
    uint8_t row;
    uint8_t col;
    uint8_t endRow      = startRow + rowsOfSubMatrix - 1;
    uint8_t endColumn   = startColumn + columnsOfSubMatrix - 1;
    for (row = startRow; row <= endRow; row++){
        for (col = startColumn; col <= endColumn; col++){
            outputSubMatrix[row - startRow][col - startColumn] = matrix[row][col];
        }
    }
}

void SetSubMatrix(uint8_t rowsOfSubMatrix, uint8_t columnsOfSubMatrix, uint8_t startRow, uint8_t startColumn, uint8_t rowsOfMatrix, uint8_t columnsOfMatrix,
                  FP subMatrix[rowsOfSubMatrix][columnsOfSubMatrix], FP outputMatrix[rowsOfMatrix][columnsOfMatrix])
{
    uint8_t row;
    uint8_t col;

    for (row = 0; row < rowsOfSubMatrix; row++){
        for (col = 0; col < columnsOfSubMatrix; col++){
            outputMatrix[startRow + row][startColumn + col] = subMatrix[row][col];
        }
    }
}

void SetMatrixColumn(uint8_t rowsOfMatrix, uint8_t columnsOfMatrix, uint8_t colNumber, FP inputVector[rowsOfMatrix], FP outputMatrix[rowsOfMatrix][columnsOfMatrix])
{
    uint8_t row;

    for (row = 0; row < columnsOfMatrix; row++){
        outputMatrix[row][colNumber] = inputVector[row];
    }
}

void SetMatrixRow(uint8_t rowsOfMatrix, uint8_t columnsOfMatrix, uint8_t rowNumber, FP inputVector[columnsOfMatrix], FP outputMatrix[rowsOfMatrix][columnsOfMatrix])
{
    uint8_t col;

    for (col = 0; col < columnsOfMatrix; col++){
        outputMatrix[rowNumber][col] = inputVector[col];
    }
}

void MatrixPseudoInverseLeft(uint8_t rowOfMatrix, uint8_t columnOfMatrix, FP inputmatrix[][columnOfMatrix], FP outputMatrix[columnOfMatrix][rowOfMatrix]){
    FP ATranspose[columnOfMatrix][rowOfMatrix];
    FP tempMatrix[columnOfMatrix][columnOfMatrix];
    FP inverseTempMatrix[columnOfMatrix][columnOfMatrix];
    MatrixTranspose(rowOfMatrix,columnOfMatrix,inputmatrix,ATranspose);
    MatrixMultiplier(columnOfMatrix,rowOfMatrix,columnOfMatrix,ATranspose,inputmatrix,tempMatrix);
    MatrixInverse(columnOfMatrix,tempMatrix,inverseTempMatrix);
    MatrixMultiplier(columnOfMatrix,columnOfMatrix,rowOfMatrix,inverseTempMatrix,ATranspose,outputMatrix);
}

void MatrixPseudoInverseRight(uint8_t rowOfMatrix, uint8_t columnOfMatrix, FP inputmatrix[][columnOfMatrix], FP outputMatrix[columnOfMatrix][rowOfMatrix]){
    FP ATranspose[columnOfMatrix][rowOfMatrix];
    FP tempMatrix[rowOfMatrix][rowOfMatrix];
    FP inverseTempMatrix[rowOfMatrix][rowOfMatrix];
    MatrixTranspose(rowOfMatrix,columnOfMatrix,inputmatrix,ATranspose);
    MatrixMultiplier(rowOfMatrix,columnOfMatrix,rowOfMatrix,inputmatrix,ATranspose,tempMatrix);
    MatrixInverse(rowOfMatrix,tempMatrix,inverseTempMatrix);
    MatrixMultiplier(columnOfMatrix,rowOfMatrix,rowOfMatrix, ATranspose,inverseTempMatrix,outputMatrix);
}

void ConvertEulerAngles321ToDCM(FP psi, FP theta, FP phi, FP dcm[3][3])
{
    FP cosPhi    = Cos(phi);
    FP sinPhi    = Sin(phi);
    FP cosTheta  = Cos(theta);
    FP sinTheta  = Sin(theta);
    FP cosPsi    = Cos(psi);
    FP sinPsi    = Sin(psi);
    dcm[0][0] = + cosTheta * cosPsi;
    dcm[0][1] = + cosTheta * sinPsi;
    dcm[0][2] = - sinTheta;
    dcm[1][0] = + sinPhi * sinTheta * cosPsi - cosPhi * sinPsi;
    dcm[1][1] = + sinPhi * sinTheta * sinPsi + cosPhi * cosPsi;
    dcm[1][2] = + sinPhi * cosTheta;
    dcm[2][0] = + cosPhi * sinTheta * cosPsi + sinPhi * sinPsi;
    dcm[2][1] = + cosPhi * sinTheta * sinPsi - sinPhi * cosPsi;
    dcm[2][2] = + cosPhi * cosTheta;
}
void cholesky(uint8_t Dim, FP IntMatrix[Dim][Dim], FP OutMatrix[Dim][Dim])
{
    MatrixZeros(Dim, Dim, OutMatrix);
    uint8_t n = Dim;
    FP s;
    uint8_t i = 0;
    uint8_t j = 0;
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < (i+1); j++)
        {
            s = 0;
            uint8_t kk = 0;
            for (kk = 0; kk < j; kk++)
            {
                s += ((OutMatrix[i][kk]) * (OutMatrix[j][kk]));
            }

            if (i == j)
            {
                OutMatrix[i][j] = sqrt((IntMatrix)[i][i] - s);
            }
            else
            {
                OutMatrix[i][j] = (1.0 / OutMatrix[j][j]) * (IntMatrix[i][j] - s);
            }
        }
    }
}

void MatrixPrint(uint8_t numberOfRows, uint8_t numberOfColumns, FP matrix[numberOfRows][numberOfColumns])

{
    uint8_t row;
    for (row = 0; row < numberOfRows; row++){
        uint8_t col;
        for (col = 0; col < numberOfColumns; col++) {
            printf("%10.6f ", matrix[row][col]);   }
        printf("\n");
    }
    printf("\n");
}

void MatrixSymmetricEigenValueAndEigenVector(const FP A[3][3],FP eigenValues[3], FP eigenVectors[3][3]){
    FP a = A[0][0];FP b = A[0][1];FP c = A[0][2];FP d = A[1][1];FP e = A[1][2];FP f = A[2][2];
    FP k1 , k2 , k3;
    FP g1, g2, n;
    FP v[3];
    k1 = a+d+f;
    k2 = b*b + c*c + e*e - a*d - a*f - d*f;
    k3 = -d*c*c - f*b*b - a*e*e + 2*b*c*e + a*d*f;
    FP x1, x1next, delta, x2, x3, fprime;
    if(k3==0){
        x1 = 0.2;
    }else{
        x1=0;
    }
    uint8_t i = 0;
    for(i=0; i< 100; i++){
        fprime=(-3*x1*x1+2*k1*x1+k2);
        if(fprime == 0){
            fprime = 0.001;
        }
        x1next = x1 - (-x1*x1*x1+k1*x1*x1+k2*x1+k3)/fprime;
        if(Fabs(x1next-x1)<0.00000001){
            x1 = x1next;
            break;
        }
        x1 = x1next;
    }
    delta = Sqrt((k1-x1)*(k1-x1)+4*k2+4*x1*(k1-x1));
    x2 = 0.5*(k1-x1+delta);
    x3 = 0.5*(k1-x1-delta);
    eigenValues[0]=x1;
    eigenValues[1]=x2;
    eigenValues[2]=x3;
    g1 = (b*e/c-d+x1)/(b-a*e/c+e*x1/c);
    g2 = ((-a+x1)/c*g1-b/c);
    v[0]=g1;v[1]=1;v[2]=g2;
    n = Sqrt(v[0]*v[0] + v[1]*v[1] + v[2]*v[2]);
    if(n==0) n=0.0000000001;
    v[0]=v[0]/n;v[1]=v[1]/n;v[2]=v[2]/n;
    eigenVectors[0][0] = v[0];
    eigenVectors[1][0] = v[1];
    eigenVectors[2][0] = v[2];
    g1 = (b*e/c-d+x2)/(b-a*e/c+e*x2/c);
    g2 = ((-a+x2)/c*g1-b/c);
    v[0]=g1;v[1]=1;v[2]=g2;
    n = Sqrt(v[0]*v[0] + v[1]*v[1] + v[2]*v[2]);
    if(n==0) n=0.0000000001;
    v[0]=v[0]/n;v[1]=v[1]/n;v[2]=v[2]/n;
    eigenVectors[0][1] = v[0];
    eigenVectors[1][1] = v[1];
    eigenVectors[2][1] = v[2];
    g1 = (b*e/c-d+x3)/(b-a*e/c+e*x3/c);
    g2 = ((-a+x3)/c*g1-b/c);
    v[0]=g1;v[1]=1;v[2]=g2;
    n = Sqrt(v[0]*v[0] + v[1]*v[1] + v[2]*v[2]);
    if(n==0) n=0.0000000001;
    v[0]=v[0]/n;v[1]=v[1]/n;v[2]=v[2]/n;
    eigenVectors[0][2] = v[0];
    eigenVectors[1][2] = v[1];
    eigenVectors[2][2] = v[2];
}

FP MatrixNormInfinity(uint8_t numberOfRows, uint8_t numberOfColumns, FP matrix[numberOfRows][numberOfColumns])
{
    FP rowSum;
    uint8_t row;
    uint8_t col;
    FP normInf=0;
    for (row = 0; row < numberOfRows; row++){
        rowSum = 0;
        for (col = 0; col < numberOfColumns; col++){
            rowSum += Fabs(matrix[row][col]);
        }
        if(rowSum >= normInf){
            normInf = rowSum;
        }
    }

    return normInf;
}

FP MatrixConditionNumber(uint8_t numberOfRowsAndColumn,FP matrix[numberOfRowsAndColumn][numberOfRowsAndColumn])
{
    FP matrixNormInf;
    FP matrixInverseNormInf;
    FP matrixInverse[numberOfRowsAndColumn][numberOfRowsAndColumn];
    matrixNormInf = MatrixNormInfinity(numberOfRowsAndColumn,numberOfRowsAndColumn,matrix);
    MatrixInverse(numberOfRowsAndColumn,matrix,matrixInverse);
    matrixInverseNormInf = MatrixNormInfinity(numberOfRowsAndColumn,numberOfRowsAndColumn,matrixInverse);
    return matrixNormInf*matrixInverseNormInf;
}

uint8_t MatrixCheckHealth(uint8_t numberOfRows, uint8_t numberOfColumns, FP Matrix[numberOfRows][numberOfColumns]){
    uint8_t row;
    uint8_t column;
    uint8_t health = 1;
    for (row = 0; row < numberOfRows; row++){
        for (column = 0; column < numberOfColumns; column++){
            if(isinf(Matrix[row][column]) || isnan(Matrix[row][column])){
                health = 0;
            }
        }
    }
    return health;
}

void SetRotationMatrixAroundChosenAxis(uint8_t rotationAxis, FP rotationAngle, FP outputRotationMatrix[3][3]){
    MatrixZeros(3,3,outputRotationMatrix);
    FP C = Cos(rotationAngle);
    FP S = Sin(rotationAngle);
    if(rotationAxis == 1){
        outputRotationMatrix[0][0] = 1;
        outputRotationMatrix[1][1] = C;
        outputRotationMatrix[1][2] = S;
        outputRotationMatrix[2][1] = -S;
        outputRotationMatrix[2][2] = C;
    }
    if(rotationAxis == 2){
        outputRotationMatrix[1][1] = 1;
        outputRotationMatrix[0][0] = C;
        outputRotationMatrix[0][2] = -S;
        outputRotationMatrix[2][0] = S;
        outputRotationMatrix[2][2] = C;
    }
    if(rotationAxis == 3){
        outputRotationMatrix[2][2] = 1;
        outputRotationMatrix[0][0] = C;
        outputRotationMatrix[0][1] = S;
        outputRotationMatrix[1][0] = -S;
        outputRotationMatrix[1][1] = C;
    }
}

void ConvertVectorToSqewSymmetricMatrix(FP inputVector[3], FP outputMatrix[3][3])
{
    FP x = inputVector[0];
    FP y = inputVector[1];
    FP z = inputVector[2];
    
    MatrixZeros(3, 3, outputMatrix);
    // first row:
    outputMatrix[0][0] = 0.0;
    outputMatrix[0][1] = -z;
    outputMatrix[0][2] =  y;
    // second row:
    outputMatrix[1][0] =  z;
    outputMatrix[1][1] = 0.0;
    outputMatrix[1][2] = -x;
    // third row:
    outputMatrix[2][0] = -y;
    outputMatrix[2][1] =  x;
    outputMatrix[2][2] = 0.0;
    
}
