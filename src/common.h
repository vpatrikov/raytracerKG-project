#ifndef COMMON_H
#define COMMON_H

#include <chrono>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <random>
#include <string>
#include <thread>
#include <vector>

const double PI = 3.14159265358979;
const double INF = 1e30;

double degrees_to_radians(double degrees) {
    return degrees * PI / 180.0;
}

double random_double() {
    thread_local std::mt19937 generator(rand());
    std::uniform_real_distribution<double> distribution(0.0, 1.0);
    return distribution(generator);
}

double random_between(double min, double max) {
    return min + (max - min) * random_double();
}

double now_seconds() {
    return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();
}

#endif
