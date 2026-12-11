#define PI  	    3.141592653589793f
#define VSIGMA      50.0f
#define WSIGMA      50.0f
#define SSIGMA      0.001f
#define WSTRAIGHT   0.1f
#define TVA         0.022f
#define MTSIZE      624


float normalPdf(float x, float sigma) {
    return exp(-0.5f * x*x / (sigma*sigma)) / (sigma * sqrt(2.0f * PI));
}

float normalizeRad(float rad) {
    return rad - 2.0f * PI * floor(rad / (2.0f * PI) + 0.5f);
}

float genrand_normal(float mu, float sigma, int index, global uint* MT) {

    // only necessary, if we use many particles (above 10000)
    if (index % MTSIZE == 0) {
        for (int i = 0; i < 623; ++i) {
            uint y = (MT[i] & 0x80000000) + (MT[(i+1) % 624] & 0x7fffffff);
            MT[i] = MT[(i + 397) % 624] ^ (y >> 1);
            if (y % 2 != 0) {
                MT[i] ^= 0x9908b0df;
            }
        }
    }

    uint y = MT[index % MTSIZE];
    y ^= (y >> 11); 
    y ^= ((y << 7) & 0x9d2c5680); 
    y ^= ((y << 15) & 0xefc60000); 
    y ^= (y >> 18); 

    float ynorm = (float)y / (float)0xffffffffUL;
    float r = sqrt(-2.0f * log(ynorm));
    float theta = 2.0f * PI * ynorm;
    float z = r * cos(theta);  

    return mu + sigma * z;
}

__kernel void sampleParticles (global float* x, global float* w, global uint* MT)
{    
    int gid = get_global_id(0);
    int index = get_global_id(0) * 6;

    float xm2 = x[index + 2];

    x[index + 5] += TVA * genrand_normal(0.0f, WSIGMA, gid, MT);
    x[index + 4] += TVA * genrand_normal(0.0f, VSIGMA, gid+1, MT);

    x[index + 3] += TVA * x[index + 4];
    x[index + 2] += TVA * x[index + 3] * x[index + 5];
    if ((x[index + 5]) >= WSTRAIGHT) {
        x[index] += (-sin(xm2) + sin(x[index + 2])) / x[index + 5];
        x[index + 1] += (cos(xm2) - cos(x[index + 2])) / x[index + 5];
    } else {
        x[index] += TVA * x[index + 3] * cos(x[index + 2]);
        x[index + 1] += TVA * x[index + 3] * sin(x[index + 2]);
    }

    x[index] += genrand_normal(0.0f, SSIGMA, gid+2, MT);
    x[index + 1] += genrand_normal(0.0f, SSIGMA, gid+3, MT);

    w[gid] = 0.0f;
}   

__kernel void weightParticles (global float* x, global const float* z, global float* w)
{
    int gid = get_global_id(0);
    int index = get_global_id(0) * 6;

    const float s1 = z[0];
    const float s2 = z[1];
    const float psi = z[2];

    const float distErr = sqrt(((x[index] - s1) * (x[index] - s1)) + ((x[index + 1] - s2) * (x[index + 1] - s2)));

    float wnew = normalPdf(distErr, 0.05f);
    
    if (x[index + 3] < 0.3f) {
        const float psiErr = normalizeRad(x[index + 2] - psi);
        wnew *= normalPdf(psiErr, 0.2f);
    }

    w[gid] = fmax(w[gid], wnew);
}

__kernel void wtotReduction(global float* w, global float* wtot, local float* localSums)
{
    int gid = get_global_id(0);
    int lid = get_local_id(0);
    int lsize = get_local_size(0);

    localSums[lid] = w[gid];

    barrier(CLK_LOCAL_MEM_FENCE);

    for (int i = lsize/2; i > 0; i >>= 1) {

        if (lid < i)
            localSums[lid] += localSums[lid + i];

        barrier(CLK_LOCAL_MEM_FENCE);
    }

    if (lid == 0)
        wtot[get_group_id(0)] = localSums[0];
}