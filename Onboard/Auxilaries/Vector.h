#ifndef VECTOR_H
#define VECTOR_H

#include "ConstantsAndMathematics.h"
void VectorZeros(uint16_t sizeOfVector, FP *vector);
void VectorZerosFloat(uint16_t sizeOfVector, float *vector);
void VectorZerosChar(uint16_t sizeOfVector, char *vector);
void FillVectorFP(uint8_t sizeOfVector, FP value, FP *vector);
void FillVectorBool(uint8_t sizeOfVector, bool value, bool *vector);
void VectorNAN(uint8_t sizeOfVector, FP *vector);
void VectorSetSubVector(uint8_t sizeOfSubVector, uint8_t sizeOfVector, uint8_t startIndex, const FP *subVector, FP *outputVector);
void VectorGetSubVector(uint8_t sizeOfVector, uint8_t sizeOfSubVector, uint8_t startIndex, const FP *vector, FP *outputSubVector);
void VectorCrossProduct(const FP *vector1, const FP *vector2, FP *outputVector); /* expects 3-element arrays */
void VectorElementwiseProduct(const FP *vector1, const FP *vector2, FP *output); /* expects 3-element arrays */
FP VectorDotProduct(const FP *vector1, const FP *vector2); /* expects 3-element arrays */
FP Angle(const FP *vector1, const FP *vector2); /* expects 3-element arrays */
FP Norm2(uint8_t sizeOfVector, const FP *vector);
FP Norm1(uint8_t sizeOfVector, const FP *vector);
FP VectorElementsSum(uint32_t sizeOfVector, const FP *vector);
FP VectorElementsMean(uint32_t sizeOfVector, const FP *vector);
FP VectorLinearRegressionMean(uint32_t sizeOfVector, FP *vectorX, FP *vectorY, double julaindate);
FP VectorElementsMeanUint16(uint32_t sizeOfVector, const uint16_t *vector);
FP VectorElementsMeanFloat(uint32_t sizeOfVector, const float *vector);
FP VectorMax(uint8_t sizeOfVector, const FP *vector);
FP VectorMin(uint8_t sizeOfVector, const FP *vector);
FP VectorAbsoluteMax(uint8_t sizeOfVector, const FP *vector);
FP VectorAbsoluteMin(uint8_t sizeOfVector, const FP *vector);
void VectorSubtract(uint8_t sizeOfVector, const FP *vector1, const FP *vector2, FP *outputVector);
void VectorSum(uint8_t sizeOfVector, const FP *vector1, const FP *vector2, FP *outputVector);
void VectorSum3(uint8_t sizeOfVector, const FP *vector1, const FP *vector2, const FP *vector3, FP *outputVector);
void VectorEqual(uint8_t sizeOfVector, const FP *vector1, FP *outputVector);
void CloneBoolVector(uint8_t sizeOfVector, const bool *vector1, bool *outputVector);
void VectorScale(uint8_t sizeOfVector, FP scaleFactor, const FP *vector, FP *outputVector);
void ConvertDCMToQuaternion(const FP *dcm, FP *quaternion);  /* dcm[9], quaternion[4] */
void ConvertQuaternionToDCM(const FP *quaternion, FP *dcm_out); /* quaternion[4], dcm_out[9] */
void VectorNormalize(uint8_t sizeOfVector, const FP *vector, FP *outputVector);
void QuaternionNormalize(FP *quaternion);                    /* quaternion[4] */
FP VectorAngle(const FP *vector1, const FP *vector2); /* expects 3-element arrays */
void CalculateQuaternionError(const FP quaternionDesired[4], const FP quaternion[4], FP quaternionError[4]);
void VectorSaturate(uint8_t sizeOfVector, FP *vector, const FP *limit);
void VectorSaturatePreserveDirection(uint8_t sizeOfVector, const FP *inputVector, FP *outputVector, const FP *limit);
uint8_t VectorCheckHealth(uint8_t sizeOfVector, const FP *vector);
void VectorToVectorTransposeMultiplierOutMatrix(uint8_t sizeOfVector, const FP *vector1, const FP *vector2, FP *outputMatrix);
void VectorPrint(uint8_t sizeOfVector, const FP *vector);
void quaternionMultiplication(FP inputQuaternion1[4], FP inputQuaternion2[4], FP outputQuaternion[4]);
#endif
