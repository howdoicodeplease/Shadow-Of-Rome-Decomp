// Recovered from area0cd.cpp: Torch_SE_Controler_0cd_49 at 0x3eb830, 536 bytes.

#ifndef RECOVERED_TORCH_SE_CONTROLER_0CD_49_CPP
#define RECOVERED_TORCH_SE_CONTROLER_0CD_49_CPP

// Recovered from ?: Torch_SE_Controler_0cd_49 at 0x3eb830, 536 bytes.
// torch template (see Torch_SE_Controler_011). Keeps a looping fire sound on
// each of the 5 torches while the listener is within 700 units, and kills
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
extern signed char torch_state[5] __attribute__((section(".sdata")));
extern unsigned char se_no __attribute__((section(".sdata")));

void Torch_SE_Controler_0cd_49(int rno)
{
    float torch_pos[5][4] __attribute__((aligned(16))) = {
        {-284.0f, 727.0f, -797.0f, 1.0f},
        {-336.0f, 711.0f, -420.0f, 1.0f},
        {-355.0f, 731.0f, -230.0f, 1.0f},
        {1240.0f, 1130.0f, 250.0f, 1.0f},
        {3190.0f, 724.0f, -170.0f, 1.0f},
    };
    unsigned char i;
    classPLAYER * pPl;
    float distance;
    sceVu0FVECTOR pl_pos;

    pPl = Work_man.get_pl_work_adr(0, 0);
    if (rno == 0) {
        for (i = 0; i < 5; i++) {
            torch_state[i] = -1;
        }
    }
    for (i = 0; i < 5; i++) {
        Vu0CopyVector(pl_pos, Snd.mpListen_pos);
        pl_pos[3] = 1.0f;
        distance = Fpu_distance(pl_pos, torch_pos[i]);
        if (distance < 700.0f) {
            if (torch_state[i] != -1) {
                se_call((torch_state[i] << 24) | 0x490c00, 0xcd1 + i, torch_pos[i], 4, 0, 0);
            } else {
                se_call((se_no << 24) | 0x490c00, 0xcd1 + i, torch_pos[i], 0, 0, 0);
                torch_state[i] = se_no;
                if (++se_no >= 8) {
                    se_no = 0;
                }
            }
        } else {
            Se_kill((torch_state[i] << 24) | 0x490c00, 0xcd1 + i);
            torch_state[i] = -1;
        }
    }
}

#endif
