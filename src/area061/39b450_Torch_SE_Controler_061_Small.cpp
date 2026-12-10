// Recovered from area061.cpp: Torch_SE_Controler_061_Small at 0x39b450, 552 bytes.

#ifndef RECOVERED_TORCH_SE_CONTROLER_061_SMALL_CPP
#define RECOVERED_TORCH_SE_CONTROLER_061_SMALL_CPP

// Recovered from ?: Torch_SE_Controler_061_Small at 0x39b450, 552 bytes.
// torch template (see Torch_SE_Controler_011). Keeps a looping fire sound on
// each of the 12 torches while the listener is within 300 units, and kills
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
extern signed char torch_state[12];
extern unsigned char se_no __attribute__((section(".sdata")));

void Torch_SE_Controler_061_Small(int rno)
{
    float torch_pos[12][4] __attribute__((aligned(16))) = {
        {11.0f, 137.0f, -1448.0f, 1.0f},
        {188.0f, 137.0f, -1448.0f, 1.0f},
        {11.0f, 137.0f, -1749.0f, 1.0f},
        {188.0f, 137.0f, -1749.0f, 1.0f},
        {11.0f, 137.0f, -2048.0f, 1.0f},
        {188.0f, 137.0f, -2048.0f, 1.0f},
        {11.0f, 137.0f, -2349.0f, 1.0f},
        {188.0f, 137.0f, -2349.0f, 1.0f},
        {11.0f, 137.0f, -2648.0f, 1.0f},
        {188.0f, 137.0f, -2648.0f, 1.0f},
        {11.0f, 137.0f, -2943.0f, 1.0f},
        {188.0f, 137.0f, -2943.0f, 1.0f},
    };
    unsigned char i;
    classPLAYER * pPl;
    float distance;
    sceVu0FVECTOR pl_pos;

    pPl = Work_man.get_pl_work_adr(0, 0);
    if (rno == 0) {
        for (i = 0; i < 12; i++) {
            torch_state[i] = -1;
        }
    }
    for (i = 0; i < 12; i++) {
        Vu0CopyVector(pl_pos, Snd.mpListen_pos);
        pl_pos[3] = 1.0f;
        distance = Fpu_distance(pl_pos, torch_pos[i]);
        if (distance < 300.0f) {
            if (torch_state[i] != -1) {
                se_call((torch_state[i] << 24) | 0x20c00, 0x614 + i, torch_pos[i], 4, 0, 0);
            } else {
                se_call((se_no << 24) | 0x20c00, 0x614 + i, torch_pos[i], 0, 0, 0);
                torch_state[i] = se_no;
                if (++se_no >= 24) {
                    se_no = 16;
                }
            }
        } else {
            Se_kill((torch_state[i] << 24) | 0x20c00, 0x614 + i);
            torch_state[i] = -1;
        }
    }
}

#endif
