#include "AbstrFunc.h"
#include <stdexcept>
#include <string>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#ifndef M_E
#define M_E 2.71828182845904523536
#endif

// Численное вычисление градиента 
std::vector<double> numericalGradient(const AbstrFunc& func, const std::vector<double>& x, double h) {
    std::vector<double> grad(x.size());
    std::vector<double> x_plus = x;

    for (size_t i = 0; i < x.size(); ++i) {
        x_plus[i] = x[i] + h;
        double f_plus = func(x_plus);

        x_plus[i] = x[i] - h;
        double f_minus = func(x_plus);

        grad[i] = (f_plus - f_minus) / (2.0 * h);
        x_plus[i] = x[i];
    }

    return grad;
}

double QuadraticFunc2D::operator()(const std::vector<double>& x) const {
    if (x.size() != 2) {
        throw std::invalid_argument("QuadraticFunc2D requires exactly 2 dimensions");
    }
    double dx = x[0] - 3.0;
    double dy = x[1] + 1.0;
    return dx * dx + dy * dy;
}

std::vector<double> QuadraticFunc2D::getGradient(const std::vector<double>& x) const {
    if (x.size() != 2) {
        throw std::invalid_argument("QuadraticFunc2D requires exactly 2 dimensions");
    }
    std::vector<double> grad(2);
    grad[0] = 2 * (x[0] - 3.0);
    grad[1] = 2 * (x[1] + 1.0);
    return grad;
}

std::string QuadraticFunc2D::getName() const {
    return "Quadratic 2D: f(x,y) = (x-3)^2 + (y+1)^2";
}

int QuadraticFunc2D::getDimension() const {
    return 2;
}

double SphereFunc3D::operator()(const std::vector<double>& x) const {
    if (x.size() != 3) {
        throw std::invalid_argument("SphereFunc3D requires exactly 3 dimensions");
    }
    double sum = 0.0;
    for (double xi : x) {
        sum += xi * xi;
    }
    return sum;
}

std::vector<double> SphereFunc3D::getGradient(const std::vector<double>& x) const {
    if (x.size() != 3) {
        throw std::invalid_argument("SphereFunc3D requires exactly 3 dimensions");
    }
    std::vector<double> grad(3);
    for (size_t i = 0; i < 3; ++i) {
        grad[i] = 2.0 * x[i];
    }
    return grad;
}

std::string SphereFunc3D::getName() const {
    return "Sphere 3D: f(x,y,z) = x^2 + y^2 + z^2";
}

int SphereFunc3D::getDimension() const {
    return 3;
}

double RastriginFunc4D::operator()(const std::vector<double>& x) const {
    if (x.size() != 4) {
        throw std::invalid_argument("RastriginFunc4D requires exactly 4 dimensions");
    }
    double sum = 0.0;
    for (double xi : x) {
        sum += xi * xi - 10.0 * std::cos(2.0 * M_PI * xi);
    }
    return 40.0 + sum; // 10 * 4 = 40
}

std::vector<double> RastriginFunc4D::getGradient(const std::vector<double>& x) const {
    if (x.size() != 4) {
        throw std::invalid_argument("RastriginFunc4D requires exactly 4 dimensions");
    }
    std::vector<double> grad(4);
    for (size_t i = 0; i < 4; ++i) {
        grad[i] = 2.0 * x[i] + 20.0 * M_PI * std::sin(2.0 * M_PI * x[i]);
    }
    return grad;
}

std::string RastriginFunc4D::getName() const {
    return "Rastrigin 4D: f(x1,x2,x3,x4) = 40 + sum(x_i^2 - 10cos(2pi*x_i))";
}

int RastriginFunc4D::getDimension() const {
    return 4;
}