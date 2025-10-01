#define _USE_MATH_DEFINES

#include <iostream>
#include <functional>
#include <cmath>
#include "utest.h/utest.h"

// Updated function signatures to take a pointer for evalCount
double ASI(double I2, const double& intervalmin, const double& intervalmax, const double& tolerance, std::function<double(double, int*)> f, int* evalCount);
double Simpson_rule(double min, double max, std::function<double(double, int*)> f, int* evalCount);

double f(double x, int* evalcounter) {
    if (evalcounter) (*evalcounter)++;  // Increment counter if it's not a nullptr
    return x + std::cos(std::pow(x, 5));
}

double f_test(double x, int* evalcounter) {
    if (evalcounter) (*evalcounter)++;  // Increment counter if it's not a nullptr
    return x;
}

UTEST(testset1, ASI_works) {
    double intervalmin = 0.0;
    double intervalmax = 1.0;
    double tolerance = 0.0001;

    int evalCount = 0;

    double result = ASI(0, intervalmin, intervalmax, tolerance, f_test, &evalCount);  // Pass pointer to evalCount

    ASSERT_EQ(result, 0.5);
}

UTEST(testset1, NegativeTolerance) {
    double intervalmin = 0.0;
    double intervalmax = 1.0;
    double tolerance = -1;

    int evalCount = 0;

    ASSERT_EXCEPTION(ASI(0, intervalmin, intervalmax, tolerance, f_test, &evalCount), std::invalid_argument);
}

UTEST_STATE();

int main(int argc, const char* const argv[]) {
    double intervalmin = 0.0;
    double intervalmax = M_PI;

    // Test for different tolerances
    double tolerances[] = { 1e-2, 1e-3, 1e-4 };

    for (double tol : tolerances) {
        int evalCount = 0;  // Initialize counter for function evaluations

        // Call the adaptive Simpson integration with evalCount tracking
        double result = ASI(0, intervalmin, intervalmax, tol, f, &evalCount);

        // Output the result and the number of function evaluations
        std::cout << "Result for tolerance " << tol << ": " << result << std::endl;
        std::cout << "Number of function evaluations: " << evalCount << std::endl;

        // Call without evalCount tracking (nullptr)
        result = ASI(0, intervalmin, intervalmax, tol, f, nullptr);
        std::cout << "Result without eval count for tolerance " << tol << ": " << result << std::endl;
    }

    return utest_main(argc, argv);
}

// Adaptive Simpson Integration (ASI) function

double Simpson_rule(double min, double max, std::function<double(double, int*)> f, int* evalCount) {
    double Mid = (min + max) / 2;
    return (max - min) / 6 * (f(min, evalCount) + 4 * f(Mid, evalCount) + f(max, evalCount));
}

double ASI(double I2, const double& intervalmin, const double& intervalmax, const double& tolerance, std::function<double(double, int*)> f, int* evalCount) {
    if (tolerance <= 0) {
        throw std::invalid_argument("Negative value is not allowed");
    }

    double midpoint = (intervalmin + intervalmax) / 2;

    // Simpson's rule for the current interval
    double I = Simpson_rule(intervalmin, intervalmax, f, evalCount);

    // Simpson's rule for two subintervals
    I2 = Simpson_rule(intervalmin, midpoint, f, evalCount) + Simpson_rule(midpoint, intervalmax, f, evalCount);

    double errorest = (I2 - I) / 15;

    // Check if error is within tolerance
    if (std::fabs(errorest) < tolerance) {
        return I2;
    }
    else {
        // Recursively apply ASI on two subintervals
        return ASI(0, intervalmin, midpoint, tolerance / 2, f, evalCount) + ASI(0, midpoint, intervalmax, tolerance / 2, f, evalCount);
    }
}
