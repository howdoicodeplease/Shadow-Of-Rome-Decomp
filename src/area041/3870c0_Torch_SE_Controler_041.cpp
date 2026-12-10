// Recovered from area041.cpp: Torch_SE_Controler_041 at 0x3870c0, 544 bytes.

#ifndef RECOVERED_TORCH_SE_CONTROLER_041_CPP
#define RECOVERED_TORCH_SE_CONTROLER_041_CPP

// Recovered from ?: Torch_SE_Controler_041 at 0x3870c0, 544 bytes.
// torch template (see Torch_SE_Controler_011). Keeps a looping fire sound on
// each of the 23 torches while the listener is within 700 units, and kills
// it when the listener moves away. Each torch takes the next sound slot
// (0 to 7) when its sound starts.

#include "include/vu0.h"

class classPLAYER;

class classWORK_MAN {
public:
    classPLAYER * get_pl_work_adr(int mode, float (*pPos)[4]);
};

class classSNDSYS {
public:
    unsigned char _pad_0[0x3160];
    float * mpListen_pos; // +0x3160
};

extern classWORK_MAN Work_man;
extern classSNDSYS Snd;

float Fpu_distance(float * vec0, float * vec1);
void se_call(unsigned int G_I_T_R, unsigned int dis_id, float * Fv, unsigned int flg, signed char Par0, unsigned char Par1);
void Se_kill(unsigned int G_I_T_R, unsigned int dis_id);

// The original keeps these as statics of the function.
extern signed char torch_state[23];
extern unsigned char se_no __attribute__((section(".sdata")));

void Torch_SE_Controler_041(int rno)
{
    float torch_pos[23][4] __attribute__((aligned(16))) = {
        {-1481.0f, 130.0f, -113.0f, 1.0f},
        {2.0f, -120.0f, 1549.0f, 1.0f},
        {-129.0f, 130.0f, -1493.0f, 1.0f},
        {-534.0f, -119.0f, -143.0f, 1.0f},
        {-534.0f, -120.0f, 141.0f, 1.0f},
        {537.0f, -119.0f, 142.0f, 1.0f},
        {539.0f, -119.0f, -143.0f, 1.0f},
        {118.0f, -119.0f, -540.0f, 1.0f},
        {-117.0f, -119.0f, -535.0f, 1.0f},
        {681.0f, 130.0f, 3138.0f, 1.0f},
        {375.0f, 131.0f, 2302.0f, 1.0f},
        {-2132.0f, 257.0f, 1795.0f, 1.0f},
        {-2262.0f, 257.0f, 1612.0f, 1.0f},
        {1678.0f, 131.0f, 0.0f, 1.0f},
        {-245.0f, 316.0f, -2175.0f, 1.0f},
        {247.0f, 316.0f, -2175.0f, 1.0f},
        {725.0f, 316.0f, -2075.0f, 1.0f},
        {1295.0f, 316.0f, -2062.0f, 1.0f},
        {2067.0f, 316.0f, -1297.0f, 1.0f},
        {2074.0f, 316.0f, -731.0f, 1.0f},
        {2065.0f, 127.0f, -1933.0f, 1.0f},
        {1924.0f, 127.0f, -2067.0f, 1.0f},
        {2763.0f, 125.0f, -1636.0f, 1.0f},
    };
    unsigned char i;
    classPLAYER * pPl;
    float distance;
    sceVu0FVECTOR pl_pos;

    pPl = Work_man.get_pl_work_adr(0, 0);
    if (rno == 0) {
        for (i = 0; i < 23; i++) {
            torch_state[i] = -1;
        }
    }
    for (i = 0; i < 23; i++) {
        Vu0CopyVector(pl_pos, Snd.mpListen_pos);
        pl_pos[3] = 1.0f;
        distance = Fpu_distance(pl_pos, torch_pos[i]);
        if (distance < 700.0f) {
            if (torch_state[i] != -1) {
                se_call((torch_state[i] << 24) | 0x20c00, 0x415 + i, torch_pos[i], 4, 0, 0);
            } else {
                se_call((se_no << 24) | 0x20c00, 0x415 + i, torch_pos[i], 0, 0, 0);
                torch_state[i] = se_no;
                if (++se_no >= 8) {
                    se_no = 0;
                }
            }
        } else {
            Se_kill((torch_state[i] << 24) | 0x20c00, 0x415 + i);
            torch_state[i] = -1;
        }
    }
}

#endif
