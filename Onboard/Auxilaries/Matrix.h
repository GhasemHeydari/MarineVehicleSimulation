#ifndef MATRIX_H
#define MATRIX_H

#include "ConstantsAndMathematics.h"

void MatrixZeros(uint8_t numberOfRows, uint8_t numberOfColumns, FP matrix[numberOfRows][numberOfColumns]);
void MatrixFill(uint8_t numberOfRows, uint8_t numberOfColumns,FP fillValue , FP matrix[numberOfRows][numberOfColumns]);
void MatrixNAN(uint8_t numberOfRows, uint8_t numberOfColumns, FP matrix[numberOfRows][numberOfColumns]);
void MatrixIdentity(uint8_t sizeOfMatrix, FP matrix[sizeOfMatrix][sizeOfMatrix]);
void MatrixDiagonalNumber(uint8_t sizeOfMatrix, FP fillValue, FP matrix[sizeOfMatrix][sizeOfMatrix]);
void MatrixDiagonalVector(uint8_t sizeOfMatrix, const FP fillValues[sizeOfMatrix], FP matrix[sizeOfMatrix][sizeOfMatrix]);
void MatrtrixSumOfRows(uint8_t numberOfRows, uint8_t numberOfColumns, FP matrix[numberOfRows][numberOfColumns], FP sum[numberOfRows]);
void MatrixSumOfColumns(uint8_t numberOfRows, uint8_t numberOfColumns, FP matrix[numberOfRows][numberOfColumns], FP sum[numberOfColumns]);
FP MatrixSumOfElements(uint8_t numberOfRows, uint8_t numberOfColumns, FP matrix[numberOfRows][numberOfColumns]);
void MatrixMeanOfRows(uint8_t numberOfRows, uint8_t numberOfColumns, FP matrix[numberOfRows][numberOfColumns], FP mean[numberOfRows]);
void MatrixMeanOfColumns(uint8_t numberOfRows, uint8_t numberOfColumns, FP matrix[numberOfRows][numberOfColumns], FP mean[numberOfColumns]);
FP MatrixMeanOfElements(uint8_t numberOfRows, uint8_t numberOfColumns, FP matrix[numberOfRows][numberOfColumns]);
FP MatrixNormL2(uint8_t numberOfRows, uint8_t numberOfColumns, FP matrix[numberOfRows][numberOfColumns]);
void MatrixMultiplier(uint8_t rowsOfMatrix1, uint8_t columnsAndRowsOfMatrix1AndMatrix2, uint8_t columnsOfMatrix2, const FP matrix1[rowsOfMatrix1][columnsAndRowsOfMatrix1AndMatrix2],
                      const FP matrix2[columnsAndRowsOfMatrix1AndMatrix2][columnsOfMatrix2], FP outputMatrix[rowsOfMatrix1][columnsOfMatrix2]);
void MatrixToVectorMultiplier(uint8_t rowsOfMatrix, uint8_t rowsOfVectorAndColumnsOfMatrix, const FP matrix[rowsOfMatrix][rowsOfVectorAndColumnsOfMatrix],
                              const FP vector[rowsOfVectorAndColumnsOfMatrix], FP outputVector[rowsOfMatrix]);
void MatrixEqual(uint8_t rowsOfMatrix, uint8_t columnsOfMatrix, const FP matrix[rowsOfMatrix][columnsOfMatrix], FP outputMatrix[rowsOfMatrix][columnsOfMatrix]);
void MatrixTranspose(uint8_t rowsOfMatrix, uint8_t columnsOfMatrix, FP matrix[rowsOfMatrix][columnsOfMatrix], FP matrixTranspose[columnsOfMatrix][rowsOfMatrix]);
void MatrixInverse(uint8_t sizeOfMatrix, const FP matrix[sizeOfMatrix][sizeOfMatrix], FP inverse[sizeOfMatrix][sizeOfMatrix]);
void MatrixSum(uint8_t rowsOfMatrix, uint8_t columnsOfMatrix, FP matrix1[rowsOfMatrix][columnsOfMatrix], FP matrix2[rowsOfMatrix][columnsOfMatrix],
               FP outputMatrix[rowsOfMatrix][columnsOfMatrix]);
void MatrixThreeSum(uint8_t rowsOfMatrix, uint8_t columnsOfMatrix, FP matrix1[rowsOfMatrix][columnsOfMatrix], FP matrix2[rowsOfMatrix][columnsOfMatrix],
                    FP matrix3[rowsOfMatrix][columnsOfMatrix], FP outputMatrix[rowsOfMatrix][columnsOfMatrix]);
void MatrixSubtract(uint8_t rowsOfMatrix, uint8_t columnsOfMatrix, FP matrix1[rowsOfMatrix][columnsOfMatrix], FP matrix2[rowsOfMatrix][columnsOfMatrix],
                    FP outputMatrix[rowsOfMatrix][columnsOfMatrix]);
void GetSubMatrix(uint8_t rowsOfMatrix, uint8_t columnsOfMatrix, uint8_t startRow, uint8_t startColumn, uint8_t rowsOfSubMatrix, uint8_t columnsOfSubMatrix,
                  FP matrix[rowsOfMatrix][columnsOfMatrix], FP outputSubMatrix[rowsOfSubMatrix][columnsOfSubMatrix]);
void SetSubMatrix(uint8_t rowsOfSubMatrix, uint8_t columnsOfSubMatrix, uint8_t startRow, uint8_t startColumn, uint8_t rowsOfMatrix, uint8_t columnsOfMatrix,
                  FP subMatrix[rowsOfSubMatrix][columnsOfSubMatrix], FP outputMatrix[rowsOfMatrix][columnsOfMatrix]);
void SetMatrixRow(uint8_t rowsOfMatrix, uint8_t columnsOfMatrix, uint8_t rowNumber, FP inputVector[columnsOfMatrix], FP outputMatrix[rowsOfMatrix][columnsOfMatrix]);
void SetMatrixColumn(uint8_t rowsOfMatrix, uint8_t columnsOfMatrix, uint8_t rowNumber, FP inputVector[columnsOfMatrix], FP outputMatrix[rowsOfMatrix][columnsOfMatrix]);
void MatrixScale(uint8_t rowsOfMatrix, uint8_t columnsOfMatrix, FP ScaleNumber, const FP inputmatrix[rowsOfMatrix][columnsOfMatrix],
                 FP outputMatrix[rowsOfMatrix][columnsOfMatrix]);
//void MatrixPseudoInverseLeft(uint8_t rowOfMatrix, uint8_t columnOfMatrix, FP inputmatrix[rowOfMatrix][columnOfMatrix], FP outputMatrix[columnOfMatrix][rowOfMatrix]);
//void MatrixPseudoInverseRight(uint8_t rowOfMatrix, uint8_t columnOfMatrix, FP inputmatrix[rowOfMatrix][columnOfMatrix], FP outputMatrix[columnOfMatrix][rowOfMatrix]);
void ConvertEulerAngles321ToDCM(FP psi, FP theta, FP phi, FP dcm[3][3]);
void cholesky(uint8_t Dim, FP IntMatrix[Dim][Dim], FP OutMatrix[Dim][Dim]);
void MatrixPrint(uint8_t numberOfRows, uint8_t numberOfColumns, FP matrix[numberOfRows][numberOfColumns]); // Just for debugging
void MatrixSymmetricEigenValueAndEigenVector(const FP A[3][3],FP eigenValues[3], FP eigenVectors[3][3]);
FP MatrixNormInfinity(uint8_t numberOfRows, uint8_t numberOfColumns, FP matrix[numberOfRows][numberOfColumns]);
FP MatrixConditionNumber(uint8_t numberOfRowsAndColumn,FP matrix[numberOfRowsAndColumn][numberOfRowsAndColumn]);
uint8_t MatrixCheckHealth(uint8_t numberOfRows, uint8_t numberOfColumns, FP Matrix[numberOfRows][numberOfColumns]);
void SetRotationMatrixAroundChosenAxis(uint8_t rotationAxis, FP rotationAngle, FP outputRotationMatrix[3][3]);
void ConvertVectorToSqewSymmetricMatrix(FP inputVector[3], FP outputMatrix[3][3]);
#endif // MATRIX_H
