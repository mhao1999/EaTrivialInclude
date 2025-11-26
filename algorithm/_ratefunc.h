#ifndef EARATEFUNC_H
#define EARATEFUNC_H

#include "EaTrivial_global.h"
#include <cmath>
#include <algorithm>

class EATRIVIAL_EXPORT _RateFunc
{
public:
    static double sigmoid(double x);

    static double smooth(double t, double inflection=10.0);
};

#endif // EARATEFUNC_H
