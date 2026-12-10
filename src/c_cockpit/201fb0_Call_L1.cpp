// Recovered from c_cockpit.cpp: Call_L1 at 0x201fb0, 32 bytes.
// Clean C: sets the byte flag at 0x4ffaec and copies src to the block at 0x4ffaf0 (Vu0CopyVectorInPlace: retail reuses the source register for the quadword).

#include "include/vu0.h"
extern float DAT_004ffaf0[4];
void Call_L1(float* src)
{
    *(unsigned char*)0x4ffaec = 1;
    Vu0CopyVectorInPlace(DAT_004ffaf0, src);
}
