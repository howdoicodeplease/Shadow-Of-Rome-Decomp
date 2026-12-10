// Fpu_normalize at 0x132b70.
// Clean C: vec0 = vec1 / |vec1|, returns |vec1| (vu0.h FpuNormalize).

#include "include/vu0.h"
float Fpu_normalize(float* vec0, float* vec1) { return FpuNormalize(vec0, vec1); }
