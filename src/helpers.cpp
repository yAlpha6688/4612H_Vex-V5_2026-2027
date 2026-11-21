#include "vex.h"

#include "vars.hpp"
#include "helpers.hpp"

namespace helpers {
    double clamp(double value, double lo, double hi) {
        return fmax(lo, fmin(hi, value));
    }
}