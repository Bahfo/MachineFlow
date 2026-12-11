#pragma once

#include <algorithm>
#include <stdexcept>
#include <iostream>
#include <vector>
#include <math.h>

using namespace std;

inline double __sum(const vector<double>& data) {
    if (data.empty()) {
        throw invalid_argument("Data cannot be empty.");
    }

    double result = 0.0;
    for (size_t i = 0; i < data.size(); i++) {
        result += data[i];
    }
    return result;
}

inline double __mean(const vector<double>& data) {
    if (data.empty()) {
        throw invalid_argument("Data cannot be empty.");
    }

    return __sum(data) / data.size();
}

inline double __median(const vector<double>& data) {
    if (data.empty()) {
        throw invalid_argument("Data cannot be empty.");
    }

    vector<double> sorted;
    sort(sorted.begin(), sorted.end());
    size_t middle = sorted.size() / 2;

    if (sorted.size() % 2 != 0) {
        return sorted[middle];
    }

    return (sorted[middle - 1] + sorted[middle]) / 2.0;
}

inline double __variance(const vector<double>& data, bool sample = false) {
    if (data.empty() || (sample && data.size() < 2)) {
        throw invalid_argument("Data cannot be empty.");
    }

    double mean = __mean(data);
    double result = 0.0;

    for (size_t i = 0; i < data.size(); i++) {
        double difference = data[i] - mean;
        result += difference * difference;
    }

    size_t denominator = sample ? data.size() - 1 : data.size();

    return result / denominator;
}

inline double __std_deviation(const vector<double>& data, bool sample = false) {
    if (data.empty()) {
        throw invalid_argument("Data cannot be empty.");
    }

    return sqrt(__variance(data, sample));
}

inline vector<double> __sort(const vector<double>& data) {
    if (data.empty()) {
        throw invalid_argument("Data cannot be empty.");
    }

    vector<double> sorted = data;
    sort(sorted.begin(), sorted.end());
    return sorted;
}

inline double __min(const vector<double>& data) {
    if (data.empty()) {
        throw invalid_argument("Data cannot be empty.");
    }

    return *min_element(data.begin(), data.end());
}

inline double __max(const vector<double>& data) {
    if (data.empty()) {
        throw invalid_argument("Data cannot be empty.");
    }

    return *max_element(data.begin(), data.end());
}

inline double __range(const vector<double>& data) {
    if (data.empty()) {
        throw invalid_argument("Data cannot be empty.");
    }

    return __max(data) - __min(data);
}

inline double __covariance(
    const vector<double>& a,
    const vector<double>& b,
    bool sample = false
) {
    if (a.size() != b.size() || a.empty() || (sample && a.size() < 2)) {
        throw invalid_argument("Data cannot be empty.");
    }

    double mean_a = __mean(a);
    double mean_b = __mean(b);
    double result = 0.0;

    for (size_t i = 0; i < a.size(); i++) {
        result += (a[i] - mean_a) * (b[i] - mean_b);
    }

    size_t denominator = sample ? a.size() - 1 : a.size();
    return result / denominator;
}

inline double __correlation(
    const vector<double>& a,
    const vector<double>& b,
    bool sample = false
) {
    double std_a = __std_deviation(a, sample);
    double std_b = __std_deviation(b, sample);

    if (std_a == 0.0 || std_b == 0.0) {
        throw invalid_argument("Data cannot be empty.");
    }

    return __covariance(a, b, sample) / (std_a * std_b);
}