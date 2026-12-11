#define PI  	    3.141592653589793f
#define VSIGMA      50.0f
#define WSIGMA      50.0f
#define SSIGMA      0.001f
#define WSTRAIGHT   0.1f
#define TVA         0.022f
#define MTSIZE      624
#define M           1024

__constant int size = M;

float normalPdf(float x, float sigma) {
    return exp(-0.5f * x*x / (sigma*sigma)) / (sigma * sqrt(2.0f * PI));
}

float normalizeRad(float rad) {
    return rad - 2.0f * PI * floor(rad / (2.0f * PI) + 0.5f);
}

float tcos(float x)
{
    return 1.0f - (x*x) / 2.0f + (x*x*x*x) / 24.0f - (x*x*x*x*x*x) / 720.0f + (x*x*x*x*x*x*x*x) / 40320.0f - (x*x*x*x*x*x*x*x*x*x) / 3628800.0f;
}

float tlog(float x)
{
    return (x - 1.0f) - ((x - 1.0f)*(x - 1.0f)) / 2.0f + ((x - 1.0f)*(x - 1.0f)*(x - 1.0f)) / 3.0f;
}

float boxMuller(float value, float mu, float sigma)
{
    // BOTTLENECK !!! Increases runtime round about 4 times !
    float r = sqrt(-2.0f * log(value));
    float theta = 2.0f * PI * value;
    float z = r * cos(theta);  

    return mu + sigma * z;
}

// __kernel 
// __attribute__((reqd_work_group_size(1, 1, 1)))
// __attribute__((vec_type_hint(float)))
// __attribute__((xcl_zero_global_work_offset))
// void genrand(__global uint* __restrict MT, __global float* __restrict randNum) 
// {
//     __local float randNumlocal[M*4];
//     __local uint MTlocal[MTSIZE];

//     __attribute__((xcl_pipeline_loop(1)))
//     __attribute__((xcl_loop_tripcount(MTSIZE, MTSIZE)))
//     readMT: for (uint itr = 0; itr < MTSIZE; ++itr)
//     {
//         MTlocal[itr] = MT[itr];
//     }

//     __attribute__((xcl_pipeline_loop(1)))
//     __attribute__((xcl_loop_tripcount(size * 4, size * 4)))
//     readRandNum: for (uint itr = 0; itr < (M * 4); ++itr)
//     {
//         randNumlocal[itr] = randNum[itr];
//     }

//     __attribute__((xcl_loop_tripcount(size * 4, size * 4)))
//     __attribute__((xcl_pipeline_loop(1)))
//     for (uint j = 0; j < (4 * M); ++j) {
//         // only necessary, if we use many particles (above 10000)
//         uint m = j % MTSIZE;
//         if (m == 0) {
//             __attribute__((xcl_loop_tripcount(MTSIZE, MTSIZE)))
//             //__attribute__((xcl_pipeline_loop(1)))
//             for (int i = 0; i < (MTSIZE-1); ++i) {
//                 uint n = (i+1) % MTSIZE;
//                 uint o = (i + 397) % MTSIZE;

//                 uint y = (MTlocal[i] & 0x80000000) + (MTlocal[n] & 0x7fffffff);
//                 MTlocal[i] = MTlocal[o] ^ (y >> 1);
//                 if (y & 1 != 0) {
//                     MTlocal[i] ^= 0x9908b0df;
//                 }
//             }
//         }

//         uint y = MTlocal[m];
//         y ^= (y >> 11); 
//         y ^= ((y << 7) & 0x9d2c5680); 
//         y ^= ((y << 15) & 0xefc60000); 
//         y ^= (y >> 18);

//         float ynorm = (float)y / (float)0xffffffffUL; 

//         randNumlocal[j] = ynorm;
//     }

//     __attribute__((xcl_pipeline_loop(1)))
//     __attribute__((xcl_loop_tripcount(size * 4, size * 4)))
//     writeRandNum: for (uint itr = 0; itr < (M * 4); ++itr)
//     {
//         randNum[itr] = randNumlocal[itr]; 
//     }

//     __attribute__((xcl_pipeline_loop(1)))
//     __attribute__((xcl_loop_tripcount(MTSIZE, MTSIZE)))
//     writeMT: for (uint itr = 0; itr < MTSIZE; ++itr)
//     {
//         MT[itr] = MTlocal[itr];
//     }
// }

float genrand_normal(local uint* MT, float mu, float sigma, int index) {


    // only necessary, if we use many particles (above 10000)
    if (index % MTSIZE == 0) {
        __attribute__((xcl_pipeline_loop(1)))
        __attribute__((xcl_loop_tripcount(MTSIZE, MTSIZE)))
        for (int i = 0; i < 623; ++i) {
            uint y = (MT[i] & 0x80000000) + (MT[(i+1) % 624] & 0x7fffffff);
            MT[i] = MT[(i + 397) % 624] ^ (y >> 1);
            if (y & 1 != 0) {
                MT[i] ^= 0x9908b0df;
            }
        }
    }

    uint y = MT[index % MTSIZE];
    y ^= (y >> 11); 
    y ^= ((y << 7) & 0x9d2c5680); 
    y ^= ((y << 15) & 0xefc60000); 
    y ^= (y >> 18); 

    // BOTTLENECK !!! Increases runtime round about 4 times !
    float ynorm = (float)y / (float)0xffffffffUL;
    float r = sqrt(-2.0f * log(ynorm));
    float theta = 2.0f * PI * ynorm;
    float z = r * cos(theta);

    return mu + sigma * z;
}

__kernel
__attribute__((reqd_work_group_size(1,1,1)))
__attribute__((vec_type_hint(float)))
__attribute__((xcl_zero_global_work_offset))
__attribute__((xcl_dataflow))
void sampleParticles (__global float* __restrict x, __global float* __restrict w, __global uint* __restrict randNum,
                      __global const float* __restrict z, __global float* __restrict wtot)
{    

    __local float xlocal[M][6];
    __local float wlocal[M];
    __local float zlocal[3];
    __local float randNumlocal[M][4];
    //__local float MTlocal[MTSIZE];

    __local float wtotlocal[1];

    __attribute__((xcl_pipeline_loop(1)))
    __attribute__((xcl_loop_tripcount(size * 6, size * 6)))
    readX: for (uint itr = 0, i = 0, j = 0; itr < (M * 6); ++itr, ++j)
    {
        if (j == 5) {
            j = 0;
            ++i;
        }
        xlocal[i][j] = x[itr];
    }

    __attribute__((xcl_pipeline_loop(1)))
    __attribute__((xcl_loop_tripcount(size * 4, size * 4)))
    readRandNum: for (uint itr = 0, i = 0, j = 0; itr < (M * 4); ++itr, ++j)
    {
        if (j == 3) {
            j = 0;
            ++i;
        }
        randNumlocal[i][j] = randNum[itr];
    }

    // __attribute__((xcl_pipeline_loop(1)))
    // __attribute__((xcl_loop_tripcount(MTSIZE, MTSIZE)))
    // readRandNum: for (uint itr = 0; itr < MTSIZE; ++itr)
    // {
    //     MTlocal[itr] = MT[itr];
    // }

    __attribute__((xcl_pipeline_loop(1)))
    __attribute__((xcl_loop_tripcount(size, size)))
    readW: for (uint itr = 0; itr < M; ++itr)
    {
        wlocal[itr] = w[itr];
    }

    __attribute__((xcl_pipeline_loop(1)))
    __attribute__((xcl_loop_tripcount(3, 3)))
    readZ: for (uint itr = 0; itr < 3; ++itr)
    {
        zlocal[itr] = z[itr];
    }

    wtotlocal[0] = wtot[0];

    __attribute__((xcl_loop_tripcount(size, size)))
    __attribute__((xcl_pipeline_loop(1)))
    sampling: for (uint index = 0; index < M; ++index)
    {
        float xm2 = xlocal[index][2];

        xlocal[index][5] += TVA * randNumlocal[index][0]; // genrand_normal(MTlocal, 0.0f, WSIGMA, index);
        xlocal[index][4] += TVA * randNumlocal[index][1]; // genrand_normal(MTlocal, 0.0f, VSIGMA, index+1);

        xlocal[index][3] += TVA * xlocal[index][4];
        xlocal[index][2] += TVA * xlocal[index][3] * xlocal[index][5];
        if ((xlocal[index][5]) >= WSTRAIGHT) {
            xlocal[index][0] += (-sin(xm2) + sin(xlocal[index][2])) / xlocal[index][5] + randNumlocal[index][2]; // genrand_normal(MTlocal, 0.0f, SSIGMA, index+2);
            xlocal[index][1] += (cos(xm2) - cos(xlocal[index][2])) / xlocal[index][5] + randNumlocal[index][3]; // genrand_normal(MTlocal, 0.0f, SSIGMA, index+3);
        } else {
            xlocal[index][0] += TVA * xlocal[index][3] * cos(xlocal[index][2]) + randNumlocal[index][2]; // genrand_normal(MTlocal, 0.0f, SSIGMA, index+2);
            xlocal[index][1] += TVA * xlocal[index][3] * sin(xlocal[index][2]) + randNumlocal[index][3]; // genrand_normal(MTlocal, 0.0f, SSIGMA, index+3);
        }

        // x[index * 6] += boxMuller(randNum[index + 2], 0.0f, SSIGMA);
        // x[index * 6 + 1] += boxMuller(randNum[index + 3], 0.0f, SSIGMA);

        wlocal[index] = 0.0f;

        const float distErr = sqrt(((xlocal[index][0] - zlocal[0]) * (xlocal[index][0] - zlocal[0])) 
                              + ((xlocal[index][1] - zlocal[1]) * (xlocal[index][1] - zlocal[1])));

        float wnew = normalPdf(distErr, 0.05f);

        if (xlocal[index][3] < 0.3f) {
            const float psiErr = normalizeRad(xlocal[index][2] - z[2]);
            wnew *= normalPdf(psiErr, 0.2f);
        }

        wlocal[index] = fmax(wlocal[index], wnew);

        wtot[0] += wlocal[index];
    }

    __attribute__((xcl_pipeline_loop(1)))
    __attribute__((xcl_loop_tripcount(size * 6, size * 6)))
    writeX: for (uint itr = 0, i = 0, j = 0; itr < (M * 6); ++itr, ++j)
    {
        if (j == 5) {
            j = 0;
            ++i;
        }
        x[itr] = xlocal[i][j]; 
    }

    __attribute__((xcl_pipeline_loop(1)))
    __attribute__((xcl_loop_tripcount(size, size)))
    writeW: for (uint itr = 0; itr < M; ++itr)
    {
        w[itr] = wlocal[itr];
    }

    wtot[0] = wtotlocal[0];

    // __attribute__((xcl_pipeline_loop(1)))
    // __attribute__((xcl_loop_tripcount(MTSIZE, MTSIZE)))
    // writeRandNum: for (uint itr = 0; itr < MTSIZE; ++itr)
    // {
    //     MT[itr] = MTlocal[itr];
    // }

    // __attribute__((xcl_loop_tripcount(M, M)))
    // __attribute__((xcl_pipeline_loop(1)))
    // sampling: for (uint index = 0; index < M; ++index)
    // {
    //     float xm2 = x[index * 6 + 2];

    //     x[index * 6 + 5] += TVA * boxMuller(randNum[index], 0.0f, WSIGMA);
    //     x[index * 6 + 4] += TVA * boxMuller(randNum[index + 1], 0.0f, VSIGMA);

    //     x[index * 6 + 3] += TVA * x[index * 6 + 4];
    //     x[index * 6 + 2] += TVA * x[index * 6 + 3] * x[index * 6 + 5];
    //     if ((x[index * 6 + 5]) >= WSTRAIGHT) {
    //         x[index * 6] += (-sin(xm2) + sin(x[index * 6 + 2])) / x[index * 6 + 5];
    //         x[index * 6 + 1] += (cos(xm2) - cos(x[index * 6 + 2])) / x[index * 6 + 5];
    //     } else {
    //         x[index * 6] += TVA * x[index * 6 + 3] * cos(x[index * 6 + 2]);
    //         x[index * 6 + 1] += TVA * x[index * 6 + 3] * sin(x[index * 6 + 2]);
    //     }

    //     x[index * 6] += boxMuller(randNum[index + 2], 0.0f, SSIGMA);
    //     x[index * 6 + 1] += boxMuller(randNum[index + 3], 0.0f, SSIGMA);

    //     w[index] = 0.0f;
    // }
}   

// __kernel void weightParticles (global float* x, global const float* z, global float* w)
// {
//     int gid = get_global_id(0);
//     int index = get_global_id(0) * 6;

//     const float s1 = z[0];
//     const float s2 = z[1];
//     const float psi = z[2];

//     const float distErr = sqrt(((x[index] - s1) * (x[index] - s1)) + ((x[index + 1] - s2) * (x[index + 1] - s2)));

//     float wnew = normalPdf(distErr, 0.05f);
    
//     if (x[index + 3] < 0.3f) {
//         const float psiErr = normalizeRad(x[index + 2] - psi);
//         wnew *= normalPdf(psiErr, 0.2f);
//     }

//     w[gid] = fmax(w[gid], wnew);
// }

// __kernel void wtotReduction(global float* w, global float* wtot, local float* localSums)
// {
//     int gid = get_global_id(0);
//     int lid = get_local_id(0);
//     int lsize = get_local_size(0);
//     //int gid = get_group_id(0) * (get_local_size(0)*2) + get_local_id(0);

//     //localSums[lid] = w[gid] + w[gid + lsize];
//     localSums[lid] = w[gid];

//     barrier(CLK_LOCAL_MEM_FENCE);

//     for (int i = lsize/2; i > 0; i >>= 1) {

//         if (lid < i)
//             localSums[lid] += localSums[lid + i];

//         barrier(CLK_LOCAL_MEM_FENCE);
//     }

//     if (lid == 0)
//         wtot[get_group_id(0)] = localSums[0];
// }