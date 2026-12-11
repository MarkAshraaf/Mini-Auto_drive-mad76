#ifndef ISVALID_H
#define ISVALID_H


#include <stdio.h>
#include <iostream>
#include <array>
#include <vector>

//extern "C"
//void useCUDA();
//#define nWaypoints 26
extern bool gridVali(const int8_t* ogh, const float* val0, const float* val1, const float* psih, const float P_p_rear_1, const float P_p_c_2);

/*
#include <stdio.h>
#include <vector>
#include <array>
#define nWaypoints 26

extern "C"
bool gridVali(std::vector<int8_t>, std::array<std::array<float, 2>, nWaypoints>, std::array<float, nWaypoints>, float, float)
*/
#endif




