#include "MWKernelHeaders.hpp"
 void __global__ __launch_bounds__(1024) ClippedReLUImpl_kernel(float* 
SugesRlPIbOVzRgNWRnl, float* iwclITrbVyVrJaArrXNr, float AHqhysOOIgbDpWZoPUFT, int BNrGqqHwfmYKIqbDbnjx) { 
int const i = blockDim.x * blockIdx.x + threadIdx.x; if (i < BNrGqqHwfmYKIqbDbnjx) { 
float tf = float(SugesRlPIbOVzRgNWRnl[i] > 0); iwclITrbVyVrJaArrXNr[i] = tf * 
((SugesRlPIbOVzRgNWRnl[i] < AHqhysOOIgbDpWZoPUFT) ? SugesRlPIbOVzRgNWRnl[i] : AHqhysOOIgbDpWZoPUFT); } }