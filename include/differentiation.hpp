#include <cmath>
#include <iostream>
#include <stdexcept>
#include <algorithm>
#include <functional>

#include "matrix.hpp"


using namespace std;

inline double __forward_differentiation(
    const function<double(double)>& f,
    double x,
    double step = 1e-5
) {
    if (step <= 0 || !isfinite(step)) {
        throw invalid_argument(
            "Differentiation step can be only positive finite value."
        );
    }

    double h_val = step * max(1.0, abs(x));
    return (f(x + h_val) - f(x)) / h_val;
}

inline double __backward_differentiation(
    const function<double(double)>& f,
    double x,
    double step = 1e-5
) {
    if (step <= 0 || !isfinite(step)) {
        throw invalid_argument(
            "Differentiation step can be only positive finite value."
        );
    }

    double h_val = step * max(1.0, abs(x));
    return (f(x) - f(x - h_val)) / h_val;
}

inline double __central_differentiation(
    const function<double(double)>& f,
    double x,
    double step = 1e-5
) {
    if (step <= 0 || !isfinite(step)) {
        throw invalid_argument(
            "Differentiation step can be only positive finite value."
        );
    }

    double h_val = step * max(1.0, abs(x));
    return (f(x + h_val) - f(x - h_val)) / (2.0 * h_val);
}

inline Matrix __partial_differentiation(
    const function<double(Matrix)>& f,
    Matrix& parameters,
    double step = 1e-5
) {
    if (step <= 0 || !isfinite(step)) {
        throw invalid_argument(
            "Differentiation step can be only positive finite value."
        );
    }

    Matrix result(parameters.rows, parameters.cols);
    Matrix working = parameters;

    for (size_t i = 0; i < parameters.rows; i++) {
        for (size_t j = 0; j < parameters.cols; j++) {
            double original = working(i, j);
            double h = step * max(1.0, abs(original));

            working(i, j) = original + h;
            double upper = f(working);

            working(i, j) = original - h;
            double lower = f(working);

            working(i, j) = original;
            result(i, j) = (upper - lower) / (2.0 * h);
        }
    }

    return result;
}

inline vector<double> __gradient_differentiation(
    const function<double(Matrix)>& f,
    Matrix& parameters,
    double step = 1e-5
) {
    vector<double> result;

    for (int i = 0; i < parameters.rows; i++) {
        double original = parameters(i, 0);
        double h = step * max(1.0, abs(original));

        parameters(i, 0) = original + h;
        double upper = f(parameters);

        parameters(i, 0) = original - h;
        double lower = f(parameters);

        parameters(i, 0) = original;

        result.push_back((upper - lower) / (2.0 * h));
    }

    return result;
}