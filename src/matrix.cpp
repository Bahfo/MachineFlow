#include "matrix.hpp"

using namespace std;

int main() {
    Matrix A(2, 3);
    Matrix B(2, 3);

    __m_fill(A, {1, 2, 3, 4, 5, 6});
    __m_fill(B, {7, 8, 9, 10, 11, 12});

    std::cout << "A:\n" << A << '\n';

    std::cout << "A + B:\n" << A + B << '\n';

    std::cout << "A - B:\n" << A - B << '\n';

    std::cout << "A * 2:\n" << A * 2.0 << '\n';

    std::cout << "Hadamard:\n" << __m_hadamard(A, B) << '\n';

    std::cout << "Transpose:\n" << __m_transpose(A) << '\n';

    Matrix C(3, 2);
    __m_fill(C, {1, 2, 3, 4, 5, 6});

    std::cout << "Matrix multiplication:\n" << A * C << '\n';

    Matrix v1(1, 3);
    Matrix v2(3, 1);

    __m_fill(v1, {1, 2, 3});
    __m_fill(v2, {4, 5, 6});

    std::cout << "Dot product: " << __m_dot(v1, v2) << '\n';

    return 0;
}