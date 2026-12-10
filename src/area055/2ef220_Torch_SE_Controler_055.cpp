// Recovered from area055.cpp: Torch_SE_Controler_055 at 0x2ef220, 544 bytes.

#ifndef RECOVERED_TORCH_SE_CONTROLER_055_CPP
#define RECOVERED_TORCH_SE_CONTROLER_055_CPP

// Recovered from ?: Torch_SE_Controler_055 at 0x2ef220, 544 bytes.
// torch template (see Torch_SE_Controler_011). Keeps a looping fire sound on
// each of the 6 torches while the listener is within 700 units, and kills
// it when the listener moves away. Each torch takes the next sound slot
// (8 to 15) when its sound starts.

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
extern signed char torch_state[6] __attribute__((section(".sdata")));
extern unsigned char se_no __attribute__((section(".sdata")));

void Torch_SE_Controler_055(int rno)
{
    float torch_pos[6][4] __attribute__((aligned(16))) = {
        {-2729.0f, 400.0f, -4952.0f, 1.0f},
        {-1653.0f, 400.0f, -5280.0f, 1.0f},
        {-962.0f, 400.0f, -3753.0f, 1.0f},
        {224.0f, 410.0f, -4320.0f, 1.0f},
        {656.0f, 445.0f, -3096.0f, 1.0f},
        {1660.0f, 444.0f, -3641.0f, 1.0f},
    };
    unsigned char i;
    classPLAYER * pPl;
    float distance;
    sceVu0FVECTOR pl_pos;

    pPl = Work_man.get_pl_work_adr(0, 0);
    if (rno == 0) {
        for (i = 0; i < 6; i++) {
            torch_state[i] = -1;
        }
    }
    for (i = 0; i < 6; i++) {
        Vu0CopyVector(pl_pos, Snd.mpListen_pos);
        pl_pos[3] = 1.0f;
        distance = Fpu_distance(pl_pos, torch_pos[i]);
        if (distance < 700.0f) {
            if (torch_state[i] != -1) {
                se_call((torch_state[i] << 24) | 0x30c00, 0x550 + i, torch_pos[i], 4, 0, 0);
            } else {
                se_call((se_no << 24) | 0x30c00, 0x550 + i, torch_pos[i], 0, 0, 0);
                torch_state[i] = se_no;
                if (++se_no >= 16) {
                    se_no = 8;
                }
            }
        } else {
            Se_kill((torch_state[i] << 24) | 0x30c00, 0x550 + i);
            torch_state[i] = -1;
        }
    }
}

#endif
