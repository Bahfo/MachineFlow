#pragma once

#include <algorithm>
#include <stdexcept>
#include <iostream>
#include <vector>

using namespace std;

double __sum(const vector<double>& data) {
    if (data.empty()) {
        throw invalid_argument("Data cannot be empty.");
    }

    double result = 0.0;
    for (size_t i = 0; i < data.size(); i++) {
        result += data[i];
    }
    return result;
}

double __mean(const vector<double>& data) {
    if (data.empty()) {
        throw invalid_argument("Data cannot be empty.");
    }

    return __sum(data) / data.size();
}

double __median(const vector<double>& data) {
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

double __variance(const vector<double>& data) {
    if (data.empty()) {
        throw invalid_argument("Data cannot be empty.");
    }
}