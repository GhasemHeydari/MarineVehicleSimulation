#include "MATLAB.h"

double mod(const double p, const double m) {
    return p - floor(p / m) * m;
}

double signum(const double s) {
    if (s > 0) {
        return 1.0;
    }

    if (s < 0) {
        return -1.0;
    }

    return 0.0;
}

double signum2(const double s) {
    if (s >= 0) {
        return 1.0;
    }
    return -1.0;
}

double sat(const double s) {
    if (s > 1) {
        return 1;
    }

    if (s < -1) {
        return -1;
    }

    return s;
}

double satExpOne(const double u, const double epsilon) {
    if (u > epsilon) {
        return 1;
    }
    else if (u < -epsilon) {
        return -1;
    }
    else{
    	return u/epsilon;
    }

}

double saturate(const double value, const double limit) {
    if(value > limit) {
        return limit;
    }

    if(value < -limit) {
        return -limit;
    }

    return value;
}

double sqr(double p) {
    return p * p;
}

double cub(double p) {
    return p * p * p;
}

double vatar(double a, double b) {
    return sqrt(a * a + b * b);
}

int max_s(int x, int y) {
    return x > y ? x : y;
}

double max_s(double x, double y) {
    return x > y ? x : y;
}

int min_s(int x, int y) {
    return x < y ? x : y;
}

double min_s(double x, double y) {
    return x < y ? x : y;
}

Vector zeros(int n) {
    return Vector(n, 0.0);
}

Matrix zeros(int n, int m) {
    return Matrix(n, m, 0.0);
}

Vector ones(int n) {
    return Vector(n, 1.0);
}

Matrix ones(int n, int m) {
    return Matrix(n, m, 1.0);
}

Matrix eye(int n)
{
    Matrix I(n, n, 0.0);
    for (int i = 0; i < n; i++) {
        I(i, i) = 1.0;
    }
    return I;
}

Matrix eye(int n, int m) {
    Matrix I(n, m, 0.0);
    int l = (m < n) ? m : n;
    for (int i = 0; i < l; i++) {
        I(i, i) = 1.0;
    }
    return I;
}
Matrix diag(int n, double* values){
    Matrix I(n, n, 0.0);
    for (int i = 0; i < n; i++) {
        I(i, i) = values[i];
    }
    return I;
}
Matrix diag(int n, int m, const double* values){
	Matrix I(n, m, 0.0);
	    int l = (m < n) ? m : n;
	    for (int i = 0; i < l; i++) {
	        I(i, i) = values[i];
	    }
	    return I;
}

double deg2rad(const double deg) {
    return deg * DEG_TO_RAD;
}

double rad2deg(const double rad) {
    return rad * RAD_TO_DEG;
}

double cosd(double x) {
    return cos(x * PiOver180);
}

double sind(double x) {
    return sin(x * PiOver180);
}

double acos2(double x, double y) {
    double z = acos(fabs(x) / sqrt(x * x + y * y));
    if (x > 0) {
        if (y > 0) {
            return z;
        } else {
            return TwoPi - z;
        }
    } else {
        if (y > 0) {
            return Pi - z;
        } else {
            return Pi + z;
        }
    }
}

Vector perturb(const Vector& data, const double sigma) {
    Vector perturbedData = data;
    for (int i = 0; i < perturbedData.length(); i++) {
        perturbedData(i) += randn_notrig(0.0, sigma);
    }
    return perturbedData;
}

double perturb(const double& data, const double sigma) {
    return data + randn_notrig(0.0, sigma);
}

double round(const double& data, const double resolution) {
    double _data = data / resolution;
    if ((_data - floor(_data)) >= 0.5) {
        return double(ceil(_data)) * resolution;
    } else {
        return double(floor(_data)) * resolution;
    }
}

Vector round(const Vector& data, const double resolution) {
    Vector roundedData = data;
    double _data;
    for (int i = 0; i < roundedData.length(); i++) {
        _data = data(i) / resolution;
        if ((_data - floor(_data)) >= 0.5) {
            roundedData(i) = double(ceil(_data)) * resolution;
        } else {
            roundedData(i) = double(floor(_data)) * resolution;
        }
    }
    return roundedData;
}
/******************************************************************************/
/* randn()
 *
 * Normally (Gaussian) distributed random numbers, using the Box-Muller
 * transformation.  This transformation takes two uniformly distributed deviates
 * within the unit circle, and transforms them into two independently
 * distributed normal deviates.  Utilizes the internal rand() function; this can
 * easily be changed to use a better and faster RNG.
 *
 * The parameters passed to the function are the mean and standard deviation of
 * the desired distribution.  The default values used, when no arguments are
 * passed, are 0 and 1 - the standard normal distribution.
 *
 *
 * Two functions are provided:
 *
 * The first uses the so-called polar version of the B-M transformation, using
 * multiple calls to a uniform RNG to ensure the initial deviates are within the
 * unit circle.  This avoids making any costly trigonometric function calls.
 *
 * The second makes only a double set of calls to the RNG, and calculates a
 * position within the unit circle with two trigonometric function calls.
 *
 * The polar version is generally superior in terms of speed; however, on some
 * systems, the optimization of the math libraries may result in better
 * performance of the second.  Try it out on the target system to see which
 * works best for you.  On my test machine (Athlon 3800+), the non-trig version
 * runs at about 3x10^6 calls/s; while the trig version runs at about
 * 1.8x10^6 calls/s (-O2 optimization).
 *
 *
 * Example calls:
 * randn_notrig();	//returns normal deviate with mean=0.0, std. deviation=1.0
 * randn_notrig(5.2,3.0);	//returns deviate with mean=5.2, std. deviation=3.0
 *
 *
 * Dependencies - requires <cmath> for the sqrt(), sin(), and cos() calls, and a
 * #defined value for PI.
 */

/******************************************************************************/
//	"Polar" version without trigonometric calls
double randn_notrig(double mu, double sigma) {
    static bool deviateAvailable = false; //	flag
    static double storedDeviate; //	deviate from previous calculation
    double polar, rsquared, var1, var2;

    //	If no deviate has been stored, the polar Box-Muller transformation is
    //	performed, producing two independent normally-distributed random
    //	deviates.  One is stored for the next round, and one is returned.
    if (!deviateAvailable) {

        //	choose pairs of uniformly distributed deviates, discarding those
        //	that don't fall within the unit circle
        do {
            var1 = 2.0 * (double(rand()) / double(RAND_MAX)) - 1.0;
            var2 = 2.0 * (double(rand()) / double(RAND_MAX)) - 1.0;
            rsquared = var1 * var1 + var2 * var2;
        } while (rsquared >= 1.0 || rsquared == 0.0);

        //	calculate polar tranformation for each deviate
        polar = sqrt(-2.0 * log(rsquared) / rsquared);

        //	store first deviate and set flag
        storedDeviate = var1 * polar;
        deviateAvailable = true;

        //	return second deviate
        return var2 * polar * sigma + mu;
    }

    //	If a deviate is available from a previous call to this function, it is
    //	returned, and the flag is set to false.
    else {
        deviateAvailable = false;
        return storedDeviate * sigma + mu;
    }
}

/******************************************************************************/
//	Standard version with trigonometric calls
double randn_trig(double mu, double sigma) {
    static bool deviateAvailable = false; //	flag
    static double storedDeviate; //	deviate from previous calculation
    double dist, angle;
    int randDist;
    //	If no deviate has been stored, the standard Box-Muller transformation is
    //	performed, producing two independent normally-distributed random
    //	deviates.  One is stored for the next round, and one is returned.
    if (!deviateAvailable) {

        //	choose a pair of uniformly distributed deviates, one for the
        //	distance and one for the angle, and perform transformations
        do{
            randDist = rand();
        }while(randDist == 0);

        dist = sqrt(-2.0 * log(double(randDist) / double(RAND_MAX)));
        angle = 2.0 * Pi * (double(rand()) / double(RAND_MAX));

        //	calculate and store first deviate and set flag
        storedDeviate = dist * cos(angle);
        deviateAvailable = true;

        //	calcaulate return second deviate
        return dist * sin(angle) * sigma + mu;
    }

    //	If a deviate is available from a previous call to this function, it is
    //	returned, and the flag is set to false.
    else {
        deviateAvailable = false;
        return storedDeviate * sigma + mu;
    }
}

Matrix chol(const Matrix& N) {
    Matrix M = N.transpose();
    int n = M.rows();
    Matrix L = zeros(n, n);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < (i + 1); j++) {
            double s = 0;
            for (int k = 0; k < j; k++) {
                s += L(i, k) * L(j, k);
            }
            L(i, j) = (i == j) ? sqrt(M(i, i) - s) : (1.0 / L(j, j) * (M(i, j) - s));
        }
    return L.transpose(); // use transpose to become the same as chol() function in Matlab.
}

Matrix CalcCholupdate(const Matrix &Sm, const Matrix& v, int UpDown){

    Matrix S = Matrix(Sm.rows(), Sm.cols());
    Matrix A = Matrix(Sm.rows(), Sm.cols());
    double r;
    double c;
    double s;
    Vector vVec = Vector(v.rows());
    double p = vVec.length();
    S.copyOf(Sm);
    for (int i = 0; i < v.rows(); i++)       vVec(i) = v(i, 0);
    for(int k = 0; k < p; k++){
        if(UpDown == 1)         r = sqrt(pow(S(k,k), 2) + pow(vVec(k), 2));
        else if (UpDown == -1)  r = sqrt(pow(S(k,k), 2) - pow(vVec(k), 2));
        c = r / S(k, k);
        s = vVec(k) / S(k, k);
        S(k, k) = r;
        for(int i = k+1; i < p; i++)
        {
            if(UpDown == 1)           S(k,i) = (S(k,i) + s * vVec(i)) / c;
            else if (UpDown == -1)    S(k,i) = (S(k,i) - s * vVec(i)) / c;
            vVec(i) = c * vVec(i) - s * S(k,i);
        }
    }

    A.copyOf(-S);
    return A;
}

Vector lineSpaceByDelta(double start, double stop, double delta) {
    int L = (int)ceil((stop - start) / delta);
    Vector array(L);
    for (int i = 0; i < L; i++) {
        array(i) = start + i * delta;
    }
    return array;
}


double saturateh(double value, double limit)
{
    return limit * tanh(value / limit);
}

double angleDiff(double x, double y) {
	double delta = x - y;
	if (delta >= Pi) {
		delta -= TwoPi;
	}
	else if (delta < -Pi) {
		delta += TwoPi;
	}
	return delta;
}

double t2jd(const double time, const double jd0){
	return (jd0 + time/86400.0);
}
