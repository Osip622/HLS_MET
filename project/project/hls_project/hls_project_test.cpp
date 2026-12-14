// File: tb_vadd.cpp

#include <iostream>
#include <cstdint>
#include <cstdlib>
#include "hls_project.h"
#include <iostream>
#include <fstream>
#include <sstream>
#define EVENT_SIZE 9
// DATA_SIZE must match the kernel's DATA_SIZE (4096)


int main() {
    // 1) Allocate E  data
    
    for (int i=0; i<EVENT_SIZE; i++){
        float energy_ar[LUT_SIZE];
    
        float met = -1;
        float phi = -999;
        readEnergy(energy_ar, i);
        find_MET(energy_ar, met, phi);
        std::cout << "met " << met << " phi " << phi <<std::endl;        
    }
        
    // 3) Call the HLS kernel
    
    
   

   
    /*
    // 4) Verify results
    bool all_ok = true;
    for (int i = 0; i < DATA_SIZE; i++) {
        uint32_t expected = in1[i] + in2[i];
        if (out[i] != expected) {
            std::cout << "Mismatch at index " << i
                      << ": expected=" << expected
                      << ", got=" << out[i] << std::endl;
            all_ok = false;
            // If you want to stop on first error, uncomment:
            // break;
        }
    }
    
    
    // 5) Print final PASS/FAIL
    if (all_ok) {
        std::cout << "=== Test PASSED: All " << DATA_SIZE
                  << " results matched ===" << std::endl;
        return EXIT_SUCCESS;
    } else {
        std::cout << "=== Test FAILED ===" << std::endl;
        return EXIT_FAILURE;
    }
    */
    return 0;
}
