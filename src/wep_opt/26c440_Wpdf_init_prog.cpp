// Recovered from wep_opt.cpp: Wpdf_init_prog at 0x26c440, 120 bytes.
// EE quadword copy through include/vu0.h

#ifndef RECOVERED_WPDF_INIT_PROG_CPP
#define RECOVERED_WPDF_INIT_PROG_CPP

#include "include/vu0.h"
typedef int WPDF_MAT[4];
struct WPDF_FREE { WPDF_MAT mat[12]; unsigned char flag[16]; };
struct JNT { char pad[48]; sceVu0FVECTOR pos; };
class classWEAPON {
public:
    char pad[144]; sceVu0FVECTOR pos; char pad2[186-160]; unsigned short jnt_num; char pad3[224-188]; JNT* pJnt;
    char pad4[1328-228]; WPDF_FREE* pFree;
};
void Wpdf_init_prog(classWEAPON* pWep)
{
    WPDF_FREE* pWf = pWep->pFree;
    int count0;
    int count1;
    for (count0 = 0; count0 < pWep->jnt_num; count0++) {
        int* pWmat; count1 = 0; pWmat = pWf->mat[count0]; for (; count1 < 4; count1++) { pWmat[count1] = 0; }
        sceVu0CopyVector(pWep->pJnt[count0].pos, pWep->pos);
        pWf->flag[count0] = 0;
    }
}

#endif
