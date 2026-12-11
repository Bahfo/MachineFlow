#pragma once

#include <stdexcept>
#include <iostream>
#include <cstddef>
#include <vector>

using namespace std;

typedef struct Matrix {
    u_int32_t rows, cols = 0;
    vector<vector<double>> data;

    Matrix(u_int32_t r, u_int32_t c)
        : rows(r), cols(c), data(r, vector<double>(c, 0.0)) {}

    double& operator()(u_int32_t r, u_int32_t c) {
        return data.at(r).at(c);
    }

    const double& operator()(u_int32_t r, u_int32_t c) const {
        return data.at(r).at(c);
    }

    Matrix operator*(double scalar) const {
        Matrix result(rows, cols);

        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                result(i, j) = (*this)(i, j) * scalar;
            }
        }

        return result;
    }

    friend Matrix operator*(const Matrix& a, const Matrix& b) {
        if (a.cols != b.rows) {
            throw invalid_argument("Matrix dimensions do not match");
        }

        Matrix result(a.rows, b.cols);

        for (int i = 0; i < a.rows; i++) {
            for (int j = 0; j < b.cols; j++) {
                for (int k = 0; k < a.cols; k++) {
                    result(i, j) += a(i, k) * b(k, j);
                }
            }
        }

        return result;
    }

    friend Matrix operator+(const Matrix& a, const Matrix& b) {
        if (a.rows != b.rows || a.cols != b.cols) {
            throw invalid_argument("Matrices dimensions do not match");
        }

        Matrix result(a.rows, a.cols);

        for (int i = 0; i < a.rows; i++) {
            for (int j = 0; j < a.cols; j++) {
                result(i, j) = a(i,j) + b(i,j);
            }
        }

        return result;
    }

    friend Matrix operator-(const Matrix& a, const Matrix& b) {
        if (a.rows != b.rows || a.cols != b.cols) {
            throw invalid_argument("Matrices dimensions do not match");
        }

        Matrix result(a.rows, a.cols);

        for (int i = 0; i < a.rows; i++) {
            for (int j = 0; j < a.cols; j++) {
                result(i, j) = a(i,j) - b(i,j);
            }
        }

        return result;
    }

    friend std::ostream& operator<<(std::ostream& os, const Matrix& m) {
        for (u_int32_t i = 0; i < m.rows; ++i) {
            for (u_int32_t j = 0; j < m.cols; ++j) {
                os << m(i, j) << " ";
            }

            os << '\n';
        }

        return os;
    }
} Matrix;

inline void __m_fill(Matrix& matrix, const vector<double>& data) {
    const size_t expected =
        static_cast<size_t>(matrix.rows) * matrix.cols;

    for (size_t i = 0; i < expected; ++i) {
        size_t row = i / matrix.cols;
        size_t col = i % matrix.cols;

        matrix(row, col) = (i < data.size()) ? data[i] : 0.0;
    }
}

inline Matrix __m_transpose(const Matrix& matrix) {
    Matrix result(matrix.cols, matrix.rows);

    for (int i = 0; i < matrix.rows; i++) {
        for (int j = 0; j < matrix.cols; j++) {
            result(j, i) = matrix(i, j);
        }
    }

    return result;
}

inline double __m_dot(const Matrix& a, const Matrix& b) {
    bool a_is_vector = (a.rows == 1 || a.cols == 1);
    bool b_is_vector = (b.rows == 1 || b.cols == 1);

    if (!a_is_vector || !b_is_vector) {
        throw invalid_argument("Dot product requires two vectors.");
    }

    size_t a_size = static_cast<size_t>(a.rows) * a.cols;
    size_t b_size = static_cast<size_t>(b.rows) * b.cols;

    if (a_size != b_size || a_size == 0) {
        throw invalid_argument("Vector sizes must match for dot product.");
    }

    double result = 0.0;

    for (size_t i = 0; i < a_size; i++) {
        double av = (a.rows == 1) ? a(0, i) : a(i, 0);
        double bv = (b.rows == 1) ? b(0, i) : b(i, 0);

        result += av * bv;
    }

    return result;
}

inline Matrix __m_hadamard(const Matrix& a, const Matrix& b) {
    if (a.rows != b.rows || a.cols != b.cols) {
        throw invalid_argument("Matrices dimensions do not match.");
    }

    Matrix result(a.rows, a.cols);

    for (int i = 0; i < a.rows; i++) {
        for (int j = 0; j < a.cols; j++) {
            result(i, j) = a(i, j) * b(i, j);
        }
    }

    return result;
}