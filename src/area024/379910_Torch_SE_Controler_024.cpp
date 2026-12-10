// Recovered from area024.cpp: Torch_SE_Controler_024 at 0x379910, 568 bytes.

#ifndef RECOVERED_TORCH_SE_CONTROLER_024_CPP
#define RECOVERED_TORCH_SE_CONTROLER_024_CPP

// Recovered from ?: Torch_SE_Controler_024 at 0x379910, 568 bytes.
// torch template (see Torch_SE_Controler_011). Keeps a looping fire sound on
// each of the 10 torches while the listener is within 700 units, and kills
// it when the listener moves away. Each torch takes the next sound slot
// (16 to 23) when its sound starts.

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
extern signed char torch_state[10];
extern unsigned char se_no __attribute__((section(".sdata")));

void Torch_SE_Controler_024(int rno)
{
    float torch_pos[10][4] __attribute__((aligned(16))) = {
        {1201.0f, 356.0f, -1612.0f, 1.0f},
        {1583.0f, 265.0f, -1957.0f, 1.0f},
        {1943.0f, 265.0f, -1957.0f, 1.0f},
        {2047.0f, 265.0f, -2349.0f, 1.0f},
        {272.0f, 434.0f, -2003.0f, 1.0f},
        {275.0f, 434.0f, -2289.0f, 1.0f},
        {193.0f, 298.0f, -1630.0f, 1.0f},
        {1786.0f, 203.0f, -2842.0f, 1.0f},
        {682.0f, 202.0f, -2822.0f, 1.0f},
        {645.0f, 123.0f, -1666.0f, 1.0f},
    };
    unsigned char i;
    classPLAYER * pPl;
    float distance;
    sceVu0FVECTOR pl_pos;

    pPl = Work_man.get_pl_work_adr(0, 0);
    if (rno == 0) {
        for (i = 0; i < 10; i++) {
            torch_state[i] = -1;
            Se_kill(0x20c00, 0x24a + i);
        }
    }
    for (i = 0; i < 10; i++) {
        Vu0CopyVector(pl_pos, Snd.mpListen_pos);
        pl_pos[3] = 1.0f;
        distance = Fpu_distance(pl_pos, torch_pos[i]);
        if (distance < 700.0f) {
            if (torch_state[i] != -1) {
                se_call((torch_state[i] << 24) | 0x20c00, 0x24a + i, torch_pos[i], 4, 0, 0);
            } else {
                se_call((se_no << 24) | 0x20c00, 0x24a + i, torch_pos[i], 0, 0, 0);
                torch_state[i] = se_no;
                if (++se_no >= 24) {
                    se_no = 16;
                }
            }
        } else {
            Se_kill((torch_state[i] << 24) | 0x20c00, 0x24a + i);
            torch_state[i] = -1;
        }
    }
}

#endif
