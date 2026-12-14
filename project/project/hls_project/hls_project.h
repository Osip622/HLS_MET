#ifndef HLS_PROJECT_H
#define HLS_PROJECT_H

#include <stdint.h>
#include <hls_stream.h>
#include <string>
#include "/home/ahead_user16/AHEAD/project/HLS_MET/LUT.h"




// -----------------------------------------------------------------------------
// Top-level kernel prototype
// -----------------------------------------------------------------------------
extern "C" {
void find_MET(const float *E, float &met, float &phi);
/*
  Vector Addition Kernel

  Arguments:
    in1  (input)  --> Input vector 1
    in2  (input)  --> Input vector 2
    out  (output) --> Output vector
    size (input)  --> Number of elements in vector
*/

}

float fastAtan2(float y, float x);
void readEnergy(float *energy_ar, int start_line);


#endif // HLS_PROJECT_H