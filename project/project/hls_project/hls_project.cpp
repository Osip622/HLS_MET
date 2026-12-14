#include <iostream>



#include "/home/ahead_user16/AHEAD/project/HLS_MET/LUT.h"
#include <math.h>
#include "hls_project.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#define SCALING_FACTOR 1.25
float fastAtan2(float y, float x) {
    const float PI = 3.14159274f;
    const float HALF_PI = 1.57079637f;

    float abs_x = std::fabs(x);
    float abs_y = std::fabs(y);

    float a = std::min(abs_x, abs_y) / std::max(abs_x, abs_y);
    float s = a * a;

    float r = ((-0.0464964749f * s + 0.15931422f) * s - 0.327622764f) * s * a + a;

    if (abs_y > abs_x) r = HALF_PI - r;
    if (x < 0) r = PI - r;
    if (y < 0) r = -r;

    return r;
}

/*
extern "C" {
    void find_MET(const float *E, float &met, float &phi) {
        #pragma HLS ARRAY_PARTITION variable=my_lut dim=2 complete
        //#pragma HLS ARRAY_PARTITION variable=my_lut dim=1 block factor=2
        
        float totEx=0;
        float totEy=0;
        for (int i = 0; i < LUT_SIZE; i += 8) {
            #pragma HLS UNROLL factor=8 
            for (int j = 0; j < 8; j++) {
                int idx = i + j;
            //#pragma HLS UNROLL factor=2
                auto calibE = E[i];
                if (idx > EM_END_INDEX) {
                    calibE = E[idx]*SCALING_FACTOR;
                };
                float frac = my_lut[idx][0];
                float ET = calibE * frac;
                float x =  my_lut[idx][1];
                float y =  my_lut[idx][2];
                float Ex = ET * x;
                float Ey = ET * y;
                totEx+=Ex;
                totEy+=Ey;
            }
            //std::cout << "totex " << totEx << std::endl;
            //std::cout << "totey " << totEy << std::endl;

        }
        //met = sqrtf(totEx*totEx+totEy*totEy);
        met = totEx*totEx+totEy*totEy;
        //std::cout << "totex " << totEx << std::endl;
        //std::cout << "totey " << totEy << std::endl;
        phi = fastAtan2(totEy, totEx);
        //std::cout <<" met " << met  << " phi " << phi <<std::endl;
    }
}
*/


extern "C" {
    void find_MET(const float *E, float &met, float &phi) {
        //#pragma HLS ARRAY_PARTITION variable=my_lut complete dim=2
        #pragma HLS ARRAY_PARTITION variable=my_lut dim=1 block factor=521
        //#pragma HLS ARRAY_PARTITION variable=my_lut complete dim=2
        
        
        float totEx=0;
        float totEy=0;
       for (int i = 0; i <LUT_SIZE; i+=14) {
           float e_x[14];
           float e_y[14];
           //#pragma HLS UNROLL factor=2
           
           
           for (int j = 0; j < 14; j++) {
            #pragma HLS UNROLL factor=14
            #pragma HLS PIPELINE II=1
            
            auto calibE = E[i];
            if (i > EM_END_INDEX) {
                calibE = E[i+j]*SCALING_FACTOR;
            };
            
            float frac = my_lut[i + j][0];
            float x_comp = my_lut[i + j][1];
            float y_comp = my_lut[i + j][2];

            float E_T = calibE * frac;
            e_x[j] += E_T * x_comp;
            e_y[j] += E_T * y_comp;
            


        }
        
        
        for (int i=0; i<14; i++){
            #pragma HLS UNROLL
            totEx+=e_x[i];
            totEy+=e_y[i];
        }
        }
        //met = sqrtf(totEx*totEx+totEy*totEy);
        met = totEx*totEx+totEy*totEy;
        std::cout << "totex " << totEx << std::endl;
        std::cout << "totey " << totEy << std::endl;
        phi = fastAtan2(totEy, totEx);
        //std::cout <<" met " << met  << " phi " << phi <<std::endl;
    }
    
}   

void readEnergy(float *energy_ar, int event_number) {
    std::ifstream file("/home/ahead_user16/AHEAD/project/newClone/HLS_MET/data.txt");
    if (!file.is_open()) {
        std::cerr << "Could not open file!" << std::endl;
    }
    
    std::string line;
    int count = 0;

    int start_line = event_number*LUT_SIZE;
    int end_line = (event_number+1)*LUT_SIZE;
    while (count < start_line) {
        std::getline(file, line);
        count++;
    }
    //std::cout<<"count " << count  << "start " << start_line << " end line " <<end_line<<std::endl;
    while (std::getline(file, line)) {
        
        if (count>=end_line){break;} 
        
        //std::cout << "im here " << count << std::endl;
        std::istringstream iss(line);
        float a, b, c, d, e;
        iss >> a >> b >> c >> d >> e;
            energy_ar[count%7295] = e;
        //std::cout << "num is " << e <<std::endl;
        count+=1;
        //std::cout<<"count " << count  << "start " << start_line << " end line " <<end_line<<std::endl;

    }
    //std::cout << energy_ar[500] << std::endl;
    file.close();
    }