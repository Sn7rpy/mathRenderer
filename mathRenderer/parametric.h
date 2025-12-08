#pragma once
#include "funcs.h"
#include <cmath>

Point Epicycloid(double t, double a, double b);

Point Epitrochoid(double t, double a, double b, double c);

Point Lissajous(double t, double a, double b, double c, double n);

Point Astroid(double t, double a);

Point ParametricCircle(double t, double r);
