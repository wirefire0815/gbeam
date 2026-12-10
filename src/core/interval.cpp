#include "core/interval.h"
#include "core/common.h"

const Interval Interval::empty = Interval(+infinity, -infinity);
const Interval Interval::universe = Interval(-infinity, +infinity);

float Interval::size() const {
    return max - min;
}

bool Interval::contains(float x) const {
    return min <= x && x <= max;
}

bool Interval::surrounds(float x) const {
    return min < x && x < max;
}

float Interval::clamp(float x) const {
    if (x < min)
        return min;
    if (x > max)
        return max;
    return x;
}
