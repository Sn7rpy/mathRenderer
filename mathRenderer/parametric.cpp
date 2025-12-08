#include "parametric.h"

Point Epicycloid(double t, double a, double b) {
    
    double x = (a + b) * std::cos(t) - b * std::cos((a / b + 1) * t);
    double y = (a + b) * std::sin(t) - b * std::sin((a / b + 1) * t);

    return { x,y };
}


Point Epitrochoid(double t, double a, double b, double c) {
    double x = (a + b) * std::cos(t) - c * std::cos((a / b + 1) * t);
    double y = (a + b) * std::sin(t) - c * std::sin((a / b + 1) * t);

    return { x,y };
}

Point Lissajous(double t, double a, double b, double c, double n) {
    double x = a * std::sin(n * t + c);
    double y = b * std::sin(t);
    return { x,y };
}

Point Astroid(double t, double a) {
    double x = a * std::pow(std::cos(t), 3);
    double y = a * std::pow(std::sin(t), 3);

    return { x,y };
}

Point ParametricCircle(double t, double r)
{
    double x = r * std::sin(t);
    double y = r * std::cos(t);
    return { x,y };
}
