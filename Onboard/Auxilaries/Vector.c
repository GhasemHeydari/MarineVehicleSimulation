#include "Vector.h"
#include <math.h> /* if not included in ConstantsAndMathematics.h */

/* Macros to index flattened 3x3 DCM buffers (row-major) */
#define DCM(r, c) ((dcm)[(r) * 3 + (c)])
#define DCM_OUT(r, c) ((dcm_out)[(r) * 3 + (c)])

void VectorZeros(uint16_t sizeOfVector, FP *vector)
{
    uint16_t i;
    for (i = 0; i < sizeOfVector; i++)
        vector[i] = 0.0;
}

void VectorZerosFloat(uint16_t sizeOfVector, float *vector)
{
    uint16_t i;
    for (i = 0; i < sizeOfVector; i++)
        vector[i] = 0.0f;
}

void VectorZerosChar(uint16_t sizeOfVector, char *vector)
{
    uint16_t i;
    for (i = 0; i < sizeOfVector; i++)
        vector[i] = 0;
}

void FillVectorFP(uint8_t sizeOfVector, FP value, FP *vector)
{
    uint8_t i;
    for (i = 0; i < sizeOfVector; i++) {
        vector[i] = value;
    }
}

void FillVectorBool(uint8_t sizeOfVector, bool value, bool *vector)
{
    uint8_t i;
    for (i = 0; i < sizeOfVector; i++)
        vector[i] = value;
}

void VectorNAN(uint8_t sizeOfVector, FP *vector)
{
    uint8_t i;
    for (i = 0; i < sizeOfVector; i++) {
        vector[i] = NAN;
    }
}

void VectorSetSubVector(uint8_t sizeOfSubVector, uint8_t sizeOfVector, uint8_t startIndex, const FP *subVector, FP *outputVector)
{
    uint8_t i;
    for (i = 0; i < sizeOfSubVector; i++) {
        outputVector[startIndex + i] = subVector[i];
    }
}

void VectorGetSubVector(uint8_t sizeOfVector, uint8_t sizeOfSubVector, uint8_t startIndex, const FP *vector, FP *outputSubVector)
{
    uint8_t i;
    for (i = 0; i < sizeOfSubVector; i++) {
        outputSubVector[i] = vector[i + startIndex];
    }
}

void VectorCrossProduct(const FP *vector1, const FP *vector2, FP *outputVector)
{
    outputVector[0] = vector1[1] * vector2[2] - vector1[2] * vector2[1];
    outputVector[1] = vector1[2] * vector2[0] - vector1[0] * vector2[2];
    outputVector[2] = vector1[0] * vector2[1] - vector1[1] * vector2[0];
}

void VectorElementwiseProduct(const FP *vector1, const FP *vector2, FP *output)
{
    VectorZeros(3, output);
    uint8_t i;
    for (i = 0; i < 3; i++) {
        output[i] = vector1[i] * vector2[i];
    }
}

FP VectorDotProduct(const FP *vector1, const FP *vector2)
{
    FP outputNumber = 0;
    uint8_t i;
    for (i = 0; i < 3; i++) {
        outputNumber += vector1[i] * vector2[i];
    }

    return outputNumber;
}

FP Angle(const FP *vector1, const FP *vector2)
{
    FP angle;
    angle = Acos(VectorDotProduct(vector1, vector2) / (Norm2(3, vector1) * Norm2(3, vector2)));

    return angle;
}

FP Norm2(uint8_t sizeOfVector, const FP *vector)
{
    FP outputNumber;
    FP c = 0;
    uint8_t i;
    for (i = 0; i < sizeOfVector; i++) {
        c += vector[i] * vector[i];
    }
    outputNumber = Sqrt(c);
    return outputNumber;
}

FP Norm1(uint8_t sizeOfVector, const FP *vector)
{
    FP outputNumber;
    FP c = 0;
    uint8_t i;
    for (i = 0; i < sizeOfVector; i++) {
        c = Fabs(vector[i]) + c;
    }
    outputNumber = c;

    return outputNumber;
}

FP VectorElementsSum(uint32_t sizeOfVector, const FP *vector)
{
    FP sumOfVector = 0;
    uint32_t i;
    for (i = 0; i < sizeOfVector; i++) {
        sumOfVector += vector[i];
    }

    return sumOfVector;
}

FP VectorElementsMean(uint32_t sizeOfVector, const FP *vector)
{
    FP meanOfVector = 0;
    meanOfVector = VectorElementsSum(sizeOfVector, vector) / (FP)sizeOfVector;

    return meanOfVector;
}

FP VectorLinearRegressionMean(uint32_t sizeOfVector, FP *vectorX, FP *vectorY, double julaindate)
{
    uint8_t flag;
    FP output = 0;
    FP b = 0;
    FP m = 0;
    FP r = 0;
    if (sizeOfVector == 1) {
        flag = 1;
    } else {
        flag = linearRegression(sizeOfVector, vectorX, vectorY, &m, &b, &r);
    }

    if (!flag) {
        output = m * julaindate + b;
    } else {
        output = vectorY[sizeOfVector - 1];
    }

    return output;
}

FP VectorMax(uint8_t sizeOfVector, const FP *vector)
{
    uint8_t i;
    FP maxValue = vector[0];
    for (i = 1; i < sizeOfVector; i++) {
        if (vector[i] > maxValue) {
            maxValue = vector[i];
        }
    }

    return maxValue;
}

FP VectorMin(uint8_t sizeOfVector, const FP *vector)
{
    uint8_t i;
    FP minValue = vector[0];
    for (i = 1; i < sizeOfVector; i++) {
        if (vector[i] < minValue) {
            minValue = vector[i];
        }
    }

    return minValue;
}

FP VectorAbsoluteMax(uint8_t sizeOfVector, const FP *vector)
{
    uint8_t i;
    FP maxValue = 0;
    for (i = 0; i < sizeOfVector; i++) {
        if (Fabs(vector[i]) > maxValue) {
            maxValue = Fabs(vector[i]);
        }
    }

    return maxValue;
}

FP VectorAbsoluteMin(uint8_t sizeOfVector, const FP *vector)
{
    uint8_t i;
    FP minValue = INFINITY;
    for (i = 0; i < sizeOfVector; i++) {
        if (Fabs(vector[i]) < minValue) {
            minValue = Fabs(vector[i]);
        }
    }

    return minValue;
}

FP VectorElementsMeanUint16(uint32_t sizeOfVector, const uint16_t *vector)
{
    uint32_t sum = 0;
    uint32_t i = 0;
    for (i = 0; i < sizeOfVector; i++) {
        sum += vector[i];
    }
    return ((FP)sum) / (FP)sizeOfVector;
}

FP VectorElementsMeanFloat(uint32_t sizeOfVector, const float *vector)
{
    float sum = 0;
    uint32_t i = 0;
    for (i = 0; i < sizeOfVector; i++) {
        sum += vector[i];
    }
    return ((FP)sum) / (FP)sizeOfVector;
}

void VectorSubtract(uint8_t sizeOfVector, const FP *vector1, const FP *vector2, FP *outputVector)
{
    uint8_t i;
    for (i = 0; i < sizeOfVector; i++) {
        outputVector[i] = vector1[i] - vector2[i];
    }
}

void VectorSum(uint8_t sizeOfVector, const FP *vector1, const FP *vector2, FP *outputVector)
{
    uint8_t i;
    for (i = 0; i < sizeOfVector; i++) {
        outputVector[i] = vector1[i] + vector2[i];
    }
}

void VectorSum3(uint8_t sizeOfVector, const FP *vector1, const FP *vector2, const FP *vector3, FP *outputVector)
{
    uint8_t i;
    for (i = 0; i < sizeOfVector; i++) {
        outputVector[i] = vector1[i] + vector2[i] + vector3[i];
    }
}

void VectorEqual(uint8_t sizeOfVector, const FP *vector1, FP *outputVector)
{
    uint8_t i;
    for (i = 0; i < sizeOfVector; i++) {
        outputVector[i] = vector1[i];
    }
}

void CloneBoolVector(uint8_t sizeOfVector, const bool *vector1, bool *outputVector)
{
    uint8_t i;
    for (i = 0; i < sizeOfVector; i++)
        outputVector[i] = vector1[i];
}

void VectorScale(uint8_t sizeOfVector, FP scaleFactor, const FP *vector, FP *outputVector)
{
    uint8_t i;
    for (i = 0; i < sizeOfVector; i++) {
        outputVector[i] = scaleFactor * vector[i];
    }
}

void ConvertDCMToQuaternion(const FP *dcm, FP *quaternion) {

    /* Notice: quaternion[3] is the scalar component. 0,1,2 are vector components, respectively. */
    FP trace = DCM(0,0) + DCM(1,1) + DCM(2,2);
    FP diagonals[3] = { DCM(0,0), DCM(1,1), DCM(2,2) };

    quaternion[3] = Sqrt(1.0 + trace) / 2;

    #define singularityThreshold 0.01

    if (quaternion[3] > singularityThreshold) { /* When far from singularity */
        quaternion[0] = (DCM(1,2) - DCM(2,1)) / quaternion[3] / 4;
        quaternion[1] = (DCM(2,0) - DCM(0,2)) / quaternion[3] / 4;
        quaternion[2] = (DCM(0,1) - DCM(1,0)) / quaternion[3] / 4;

    } else if ((diagonals[0] >= diagonals[1]) && (diagonals[0] >= diagonals[2])){ /* When near singularity and q[0] is the biggest */

        quaternion[0] = Sqrt(1 + diagonals[0] - diagonals[1] - diagonals[2]) / 2;
        quaternion[3] = (DCM(1,2) - DCM(2,1)) / quaternion[0] / 4;
        quaternion[2] = (DCM(0,2) + DCM(2,0)) / quaternion[0] / 4;
        quaternion[1] = (DCM(0,1) + DCM(1,0)) / quaternion[0] / 4;
    } else if (diagonals[1] > diagonals[2]) { /* When near singularity and q[1] is the biggest */

        quaternion[1] = Sqrt(1 - diagonals[0] + diagonals[1] - diagonals[2]) / 2;
        quaternion[2] = (DCM(2,1) + DCM(1,2)) / quaternion[1] / 4;
        quaternion[3] = (DCM(2,0) - DCM(0,2)) / quaternion[1] / 4;
        quaternion[0] = (DCM(1,0) + DCM(0,1)) / quaternion[1] / 4;
    } else { /* When near singularity and q[2] is the biggest */

        quaternion[2] = Sqrt(1 - diagonals[0] - diagonals[1] + diagonals[2]) / 2;
        quaternion[1] = (DCM(2,1) + DCM(1,2)) / quaternion[2] / 4;
        quaternion[0] = (DCM(2,0) + DCM(0,2)) / quaternion[2] / 4;
        quaternion[3] = (DCM(0,1) - DCM(1,0)) / quaternion[2] / 4;
    }

    QuaternionNormalize(quaternion);
}

void ConvertQuaternionToDCM(const FP *quaternion, FP *dcm_out)
{
    double q1, q2, q3, q4;
    q1 = quaternion[0];
    q2 = quaternion[1];
    q3 = quaternion[2];
    q4 = quaternion[3];

    DCM_OUT(0,0) =  1 - (2*(q2*q2 + q3*q3));
    DCM_OUT(0,1) =  2 * (q1 * q2 + q3 * q4);
    DCM_OUT(0,2) =  2 * (q1 * q3 - q2 * q4);
    DCM_OUT(1,0) =  2 * (q1 * q2 - q3 * q4);
    DCM_OUT(1,1) =  1 - (2*(q1*q1 + q3*q3));
    DCM_OUT(1,2) =  2 * (q2 * q3 + q1 * q4);
    DCM_OUT(2,0) =  2 * (q1 * q3 + q2 * q4);
    DCM_OUT(2,1) =  2 * (q2 * q3 - q1 * q4);
    DCM_OUT(2,2) =  1 - (2*(q1*q1 + q2*q2));
}

void VectorNormalize(uint8_t sizeOfVector, const FP *vector, FP *outputVector)
{
    FP norm = 0;

    norm = Norm2(sizeOfVector, vector);
    uint8_t i;
    if (norm != 0) {
        for (i = 0; i < sizeOfVector; i++) {
            outputVector[i] = vector[i] / norm;
        }
    } else {
        for (i = 0; i < sizeOfVector; i++) {
            outputVector[i] = vector[i];
        }
    }
}

FP VectorAngle(const FP *vector1, const FP *vector2)
{
    FP vector1Normalized[3];
    FP vector2Normalized[3];
    VectorNormalize(3, vector1, vector1Normalized);
    VectorNormalize(3, vector2, vector2Normalized);

    return Acos(VectorDotProduct(vector1Normalized, vector2Normalized));
}

void QuaternionNormalize(FP *quaternion)
{
    FP outputQuaternion[4];
    VectorZeros(4, outputQuaternion);
    VectorNormalize(4, quaternion, outputQuaternion);
    FP norm = Norm2(4, outputQuaternion);
    if (norm == 0 || isinf(norm)) {
        outputQuaternion[3] = 1;
    }
    VectorEqual(4, outputQuaternion, quaternion);
}

void CalculateQuaternionError(const FP quaternionDesired[4], const FP quaternion[4], FP quaternionError[4])
{
    /* q3 is the scalar value of quaternion */
    quaternionError[0] = +quaternionDesired[3] * quaternion[0] + quaternionDesired[2] * quaternion[1] - quaternionDesired[1] * quaternion[2] - quaternionDesired[0] * quaternion[3];
    quaternionError[1] = -quaternionDesired[2] * quaternion[0] + quaternionDesired[3] * quaternion[1] + quaternionDesired[0] * quaternion[2] - quaternionDesired[1] * quaternion[3];
    quaternionError[2] = +quaternionDesired[1] * quaternion[0] - quaternionDesired[0] * quaternion[1] + quaternionDesired[3] * quaternion[2] - quaternionDesired[2] * quaternion[3];
    quaternionError[3] = +quaternionDesired[0] * quaternion[0] + quaternionDesired[1] * quaternion[1] + quaternionDesired[2] * quaternion[2] + quaternionDesired[3] * quaternion[3];

    if (quaternionError[3] < 0.0) {
        VectorScale(4, -1, quaternionError, quaternionError);
    }

    QuaternionNormalize(quaternionError);
}

void VectorSaturate(uint8_t sizeOfVector, FP *vector, const FP *limit)
{
    uint8_t i = 0;
    for (i = 0; i < sizeOfVector; i++) {
        if (fabs(vector[i]) > limit[i]) {
            vector[i] = Sign(vector[i]) * limit[i];
        }
    }
}

void VectorSaturatePreserveDirection(uint8_t sizeOfVector, const FP *inputVector, FP *outputVector, const FP *limit)
{
    uint8_t i;
    bool needsSaturation = false;
    FP MaxDipole = 0;
    FP ratio = 1;
    for (i = 0; i < 3; i++) {
        if (Fabs(inputVector[i]) >= limit[i]) {
            needsSaturation = true;
            if (Fabs(inputVector[i]) >= MaxDipole) {
                MaxDipole = Fabs(inputVector[i]);
                ratio = limit[i] / Fabs(inputVector[i]);
            }
        }
    }
    if (needsSaturation == true) {
        VectorScale(3, ratio, inputVector, outputVector);
    } else {
        VectorEqual(3, inputVector, outputVector);
    }
}

uint8_t VectorCheckHealth(uint8_t sizeOfVector, const FP *vector)
{
    uint8_t row;
    uint8_t health = 1;
    for (row = 0; row < sizeOfVector; row++) {
        if (isinf(vector[row]) || isnan(vector[row])) {
            health = 0;
        }
    }
    return health;
}

void VectorToVectorTransposeMultiplierOutMatrix(uint8_t sizeOfVector, const FP *vector1, const FP *vector2, FP *outputMatrix)
{
    /* outputMatrix is flattened row-major: out[r * size + c] = vector1[r] * vector2[c] */
    uint8_t r, c;
    for (r = 0; r < sizeOfVector; r++) {
        for (c = 0; c < sizeOfVector; c++) {
            outputMatrix[r * sizeOfVector + c] = vector1[r] * vector2[c];
        }
    }

}

void quaternionMultiplication(FP inputQuaternion1[4], FP inputQuaternion2[4], FP outputQuaternion[4])
{
    FP quaternion1[Four];
    FP quaternion2[Four];

    VectorNormalize(Four,inputQuaternion1, quaternion1);
    VectorNormalize(Four,inputQuaternion2, quaternion2);

    FP q1 = quaternion1[0];
    FP q2 = quaternion1[1];
    FP q3 = quaternion1[2];
    FP q4 = quaternion1[3];

    VectorZeros(4, outputQuaternion);
    outputQuaternion[0] = q4*quaternion2[0] + q3*quaternion2[1] - q2*quaternion2[2] + q1*quaternion2[3];
    outputQuaternion[1] =-q3*quaternion2[0] + q4*quaternion2[1] + q1*quaternion2[2] + q2*quaternion2[3];
    outputQuaternion[2] = q2*quaternion2[0] - q1*quaternion2[1] + q4*quaternion2[2] + q3*quaternion2[3];
    outputQuaternion[3] =-q1*quaternion2[0] - q2*quaternion2[1] - q3*quaternion2[2] + q4*quaternion2[3];

    VectorNormalize(Four, outputQuaternion, outputQuaternion);
}
