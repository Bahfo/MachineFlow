/**
 * File to test differentiation methods.
 * Bahaa Nofal - 2026.
 */

#include <math.h>
#include <functional>

#include "matrix.hpp"
#include "differentiation.hpp"

using namespace std;
Matrix matrix_A(3,4);
Matrix matrix_B(3,4);
Matrix matrix_C(3,4);

function<double(double)> f = [](double x) {
        return x*x + x*3 + 1;
    };

function<double(double)> g = [](double y) {
    return y*y*y + 2*sin(y) - 1;
};

function<double(const Matrix&)> h = [](const Matrix& p) {
    double x = p(0, 0);
    double y = p(1, 0);

    return x * x + 3.0 * y * y + 2.0 * x * y;
};

int main() {
    __m_fill(matrix_A, {
        1.0, 2.3, 1.31, 2.2, 
        3.0, M_PI, 1.23, 1.4734, 
        2.123, -34.200, 33.22, -11.00
    });

    __m_fill(matrix_B, {
        -4.0, -2.3, 1.00, 2.2, 
        3.0, M_PI, 1.23, 1.4734, 
        0.123, -12.200, 33.22, 0.00
    });

    __m_fill(matrix_C, {
        M_1_PIf32x, 2.3, 1.31, 2.2, 
        3.0, M_PI, 1.23, 1.121, 
        0.123, -0.1, 13.5, M_1_PIf32
    });

    // Differentiation for Function f(x) at six points:
    cout << "f'(1) equals: " << __forward_differentiation(f, 1.0) << endl;
    cout << "f'(2) equals: " << __forward_differentiation(f, 2.0) << endl;
    cout << "f'(3) equals: " << __forward_differentiation(f, 3.0) << endl;
    cout << "f'(-1) equals: " << __forward_differentiation(f, -1.0) << endl;
    cout << "f'(-2) equals: " << __forward_differentiation(f, -2.0) << endl;
    cout << "f'(-3) equals: " << __forward_differentiation(f, -3.0) << endl;

    // Differentiation for Function g(x) at six points:
    cout << "g'(1) equals: " << __backward_differentiation(g, 1.0) << endl;
    cout << "g'(2) equals: " << __backward_differentiation(g, 2.0) << endl;
    cout << "g'(3) equals: " << __backward_differentiation(g, 3.0) << endl;
    cout << "g'(-1) equals: " << __backward_differentiation(g, -1.0) << endl;
    cout << "g'(-2) equals: " << __backward_differentiation(g, -2.0) << endl;
    cout << "g'(-3) equals: " << __backward_differentiation(g, -3.0) << endl;

    // Differentiation for Function h(x) at six points:
    cout << "h'(A) equals: " << __partial_differentiation(h, matrix_A) << endl;
    cout << "h'(B) equals: " << __partial_differentiation(h, matrix_B) << endl;
    cout << "h'(C) equals: " << __partial_differentiation(h, matrix_C) << endl;
    return 0;
}