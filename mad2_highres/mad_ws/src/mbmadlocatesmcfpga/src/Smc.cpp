#define PI  	    3.141592653589793f
#define VSIGMA      50.0f
#define WSIGMA      50.0f
#define SSIGMA      0.001f
#define WSTRAIGHT   0.1f
#define TVA         0.022f
#define MTSIZE      624
#define M           1024

#include <stdio.h>
#include <math.h>

    const int size = M;

    float normalPdf(float x, float sigma) {
        return expf(-0.5f * x*x / (sigma*sigma)) / (sigma * sqrtf(2.0f * PI));
    }

    float normalizeRad(float rad) {
        return rad - 2.0f * PI * floorf(rad / (2.0f * PI) + 0.5f);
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
        #pragma HLS INLINE=off
        
        float r = sqrtf(-2.0f * logf(value));
        float theta = 2.0f * PI * value;
        float z = r * cosf(theta);  

        return mu + sigma * z;
    }

extern "C" {

    void sampleParticles (volatile float* x, volatile float* w, volatile unsigned int* randNum)
    {    
        #pragma HLS INTERFACE m_axi port=x       offset=slave bundle=gmem0 depth=6144
        #pragma HLS INTERFACE m_axi port=w       offset=slave bundle=gmem1 depth=6144
        #pragma HLS INTERFACE m_axi port=randNum offset=slave bundle=gmem2 depth=6144

        //#pragma DATAFLOW
        sampling: for (unsigned int i = 0u; i < size; ++i)
        {
            #pragma HLS PIPELINE II=1

            unsigned int index = i * 6u;

            // LOAD

            float xm2 = x[index + 2];

            float x0 = x[index];
            float x1 = x[index + 1];
            float x2 = xm2;
            float x3 = x[index + 3];
            float x4 = x[index + 4];
            float x5 = x[index + 5];

            float wRand = randNum[i * 4];
            float vRand = randNum[i * 4 + 1];
            float s1Rand = randNum[i * 4 + 2];
            float s2Rand = randNum[i * 4 + 3];

            // COMPUTE

            x5 += TVA * wRand; //boxMuller(wRand, 0.0f, WSIGMA);
            x4 += TVA * vRand; //boxMuller(vRand, 0.0f, VSIGMA);

            x3 += TVA * x4;
            x2 += TVA * x3 * x5;
            if (x5 >= WSTRAIGHT) {
                x0 += (-sinf(xm2) + sinf(x2)) / x5 + s1Rand;
                x1 += (cosf(xm2) - cosf(x2)) / x5 + s1Rand;
            } else {
                x0 += TVA * x3 * cosf(x2) + s1Rand;
                x1 += TVA * x3 * sinf(x2) + s2Rand;
            }

            // x0 += s1Rand; //boxMuller(s1Rand, 0.0f, SSIGMA);
            // x1 += s2Rand; //boxMuller(s2Rand, 0.0f, SSIGMA);

            // STORE

            w[i] = 0.0f;

            x[index] = x0;
            x[index + 1] = x1;
            x[index + 2] = x2;
            x[index + 3] = x3;
            x[index + 4] = x4;
            x[index + 5] = x5;
        }
    }   
}