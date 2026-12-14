// Sorted LUT AXIS METHOD strips, both barrel and endcap
#ifndef LUT_HPP
#define LUT_HPP

#include <ap_fixed.h>
#include <ap_int.h>


// These indices define:
// BARREL_START_INDEX: the index where barrel hashid's begin. Before that is negative endcap
// BARREL_END_INDEX: the index where barrel hashids stop. Positive endcap hashids begin.
// Similarly, there are layer indices for barrel strip modules. More layer indices will be added later on. 
#define EM_END_INDEX 3647



// Define a type alias for ap_fixed to easily change precision later
typedef ap_fixed<24,16> fixed_t;

struct LookupData {
    fixed_t fraction;
    fixed_t x;
    fixed_t y;
};


static const LookupData layerID_map[] = 
