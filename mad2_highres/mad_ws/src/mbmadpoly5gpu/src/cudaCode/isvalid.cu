#include "isvalid.h"
#include <cuda.h>

#include <cuda.h>
#include <cuda_runtime.h>
//#include <device_functions.h>
#include <device_launch_parameters.h>
//#include <stdio.h>
#include <iostream>
//#include <array>
//#include <vector>
#include <cstdint>
#include <cstddef>
#include <stdio.h>

#define SIZE_OG 15000	// size of occupancy grid
#define nWaypoints 26 // size of way points for collision check
#define xSize 18 //size of scan points in car longitudinal direction, int(P_p_c_1 / (0.5F * ds)) + 1;
#define ySize 10 //size of scan points in car lateral direction, int(P_p_c_2 / (0.5F * ds)) + 1;
// xSize* ySize should be even number to carry out reduction



#define CHECK(res) { if(res != cudaSuccess){printf("Error £º%s:%d , ", __FILE__,__LINE__);   \
printf("code : %d , reason : %s \n", res,cudaGetErrorString(res));exit(-1);}}

__device__
bool isValid(const float s1, const float s2, const int8_t* gridArr)
{
  const float ds{ 0.02F };
  uint32_t s1q = uint32_t(floor(s1 / ds)) + 1;
  uint32_t s2q = uint32_t(floor(s2 / ds)) + 1;
  uint32_t n { 150 }; //to be optimized
  uint32_t idx{ s2q * n + s1q };
  bool valid{ false };
  if (idx < SIZE_OG) //tbd:
    valid = (gridArr[idx]<=0);// not occupied, return true
  return valid;
}

__global__ void kernel(const float* s1Arr, const float* s2Arr, const float* psiArr
  , const float P_p_rear_1, const float P_p_c_2, const int8_t* gridArr, bool* isBlockValid_d)
{
  unsigned int bx{ blockIdx.x };
  float ds{ 0.02F };
  float ds11 = cosf(psiArr[bx]);
  float ds12 = sinf(psiArr[bx]);
  float ds21 = -ds12;
  float ds22 = ds11;
  float s01 = s1Arr[bx] + P_p_rear_1 * ds11 - P_p_c_2 * 0.5F * ds21;
  float s02 = s2Arr[bx] + P_p_rear_1 * ds12 - P_p_c_2 * 0.5F * ds22;
  // share memory in block for occupancys: necessary to save in a matrix for batch process
  __shared__ bool gValids[xSize*ySize];
  if ((threadIdx.x < xSize) && (threadIdx.y < ySize)) {
    float s1 = s01 + threadIdx.x * 0.5F * ds * ds11 + threadIdx.y * 0.5F * ds * ds21;
    float s2 = s02 + threadIdx.x * 0.5F * ds * ds12 + threadIdx.y * 0.5F * ds * ds22;
    //search the occupancy and save in shared space of block
    gValids[threadIdx.x + threadIdx.y*xSize] = isValid(s1, s2, gridArr);

  }//end if
  // synchronize to make sure occupancies of all car points are loaded
  __syncthreads();

  // reduction solution
  unsigned int tid = threadIdx.x + threadIdx.y * xSize;
  int xySize{ xSize*ySize};
  for (unsigned int stride = 1; stride < xySize; stride*= 2) {
    std::size_t idx = 2 * stride * tid;
    if (idx < xySize) {
      if (idx + stride < xySize) {
        gValids[idx] = (gValids[idx] && gValids[idx + stride]);
      }
    }
    __syncthreads();
  }
  // save result in global Memory
  if (tid == 0) {
    isBlockValid_d[blockIdx.x] = gValids[tid];
  }
}


//extern "C" bool gridVali(const std::vector<int8_t>& og, const std::array<std::array<float, 2>, nWaypoints>& vals, const std::array<float, nWaypoints>& psis,
  //const float P_p_rear_1, const float P_p_c_2)
//extern "C" bool gridVali(const int8_t* ogh, const float* val1, float* val2, const float* psih, const float P_p_rear_1, const float P_p_c_2)
extern bool gridVali(const int8_t* ogh, const float* val0, const float* val1, const float* psih, const float P_p_rear_1, const float P_p_c_2)
{
  // tracing
  cudaEvent_t start, stop1, stop2;
  float time1 {0.0F}, time2 {0.0F};
  cudaEventCreate(&start);
  cudaEventCreate(&stop1);
  cudaEventCreate(&stop2);
//  cudaEventCreate(&stop3);
  // device memory
  float* s1d;
  float* s2d;
  float* psid;
  int8_t* ogd;
  std::size_t sizeAlloc{ nWaypoints * sizeof(float) };
  cudaMalloc((void**)&s1d, sizeAlloc);
  cudaMalloc((void**)&s2d, sizeAlloc);
  cudaMalloc((void**)&psid, sizeAlloc);
  cudaMalloc((void**)&ogd, SIZE_OG * sizeof(int8_t));
  // host memory to device memory
  cudaEventRecord(start,0);
  cudaMemcpy(s1d, val0, sizeAlloc, cudaMemcpyHostToDevice);
  cudaMemcpy(s2d, val1, sizeAlloc, cudaMemcpyHostToDevice);
  cudaMemcpy(psid, psih, sizeAlloc, cudaMemcpyHostToDevice);
  cudaMemcpy(ogd, ogh, SIZE_OG * sizeof(int8_t), cudaMemcpyHostToDevice);
  cudaEventRecord(stop1,0);
  cudaEventSynchronize(stop1);
  cudaEventElapsedTime(&time1,start,stop1);
  /*
  //test ogh
  unsigned int c1 {0};
  unsigned int c2 {0};
  for (size_t i= 0; i< SIZE_OG; ++i) {
    if (*(ogh+i)> 0){
      c1++;
    }
    else {
      c2++;
    }
  }
  printf("counter for 1 : %u , counter for 0 : %u\n",c1, c2 );
  //printf("val0.at(0): %f\n",val0[0]);
  */


  //thread dimension
  dim3 dimBlock{ xSize, ySize };
  // memory output
  bool* isBlockValid;
  bool* isBlockValid_d;
  isBlockValid = (bool*)malloc(nWaypoints*sizeof(bool));
  cudaMalloc((void**)&isBlockValid_d, nWaypoints * sizeof(bool));
  //cudaEventRecord(stop);
  //cudaEventSynchronize(stop);
  //cudaEventElapsedTime(&milliseconds, start, stop);
  //std::cout << "GPU memory time: " << milliseconds << " ms" << std::endl;
  //cudaEventRecord(start);
  // kernel call
  kernel <<<nWaypoints, dimBlock>>> (s1d, s2d, psid, P_p_rear_1, P_p_c_2, ogd, isBlockValid_d);
  cudaEventRecord(stop2,0);
  cudaEventSynchronize(stop2);
  cudaEventElapsedTime(&time2,start,stop2);
  cudaMemcpy(isBlockValid, isBlockValid_d, nWaypoints * sizeof(bool), cudaMemcpyDeviceToHost);
//  cudaEventRecord(stop3,0);
//  cudaEventSynchronize(stop3);
//  cudaEventElapsedTime(&time3,start,stop3);
  printf("%f %f ", time1, time2);
  cudaEventDestroy(start);
  cudaEventDestroy(stop1);
  cudaEventDestroy(stop2);
//  cudaEventDestroy(stop3);
  cudaFree(s1d);
  cudaFree(s2d);
  cudaFree(psid);
  cudaFree(ogd);
  cudaFree(isBlockValid_d);
  bool ret{ true };
  for (int i = 0; i < nWaypoints; ++i) {
    ret = ret && isBlockValid[i];
    //printf("%i ",isBlockValid[i]);
  }
  free(isBlockValid);
  //printf("gridVali %i\n",ret);
  return ret; //if occupied, then invalid
  // if not occupied and valid, return true

  //bool test {true};
  //return test;
}

/*

__global__ void foo()
{7
    printf("CUDA!\n");
}


void useCUDA()
{

    foo<<<1,5>>>();
    CHECK(cudaDeviceSynchronize());

}
*/

