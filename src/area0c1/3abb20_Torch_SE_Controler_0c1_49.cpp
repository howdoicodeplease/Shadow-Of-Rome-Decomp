// Recovered from area0c1.cpp: Torch_SE_Controler_0c1_49 at 0x3abb20, 544 bytes.

#ifndef RECOVERED_TORCH_SE_CONTROLER_0C1_49_CPP
#define RECOVERED_TORCH_SE_CONTROLER_0C1_49_CPP

// Recovered from ?: Torch_SE_Controler_0c1_49 at 0x3abb20, 544 bytes.
// torch template (see Torch_SE_Controler_011). Keeps a looping fire sound on
// each of the 19 torches while the listener is within 700 units, and kills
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
extern signed char torch_state[19];
extern unsigned char se_no __attribute__((section(".sdata")));

void Torch_SE_Controler_0c1_49(int rno)
{
    float torch_pos[19][4] __attribute__((aligned(16))) = {
        {-319.0f, 592.0f, 1150.0f, 1.0f},
        {-267.0f, 242.0f, 1154.0f, 1.0f},
        {-579.0f, 589.0f, 1008.0f, 1.0f},
        {-444.0f, 219.0f, 1051.0f, 1.0f},
        {-829.0f, 180.0f, 1001.0f, 1.0f},
        {1103.0f, 70.0f, -100.0f, 1.0f},
        {1103.0f, 70.0f, -960.0f, 1.0f},
        {-970.0f, 310.0f, 831.0f, 1.0f},
        {-949.0f, 340.0f, 407.0f, 1.0f},
        {-1111.0f, 498.0f, 470.0f, 1.0f},
        {-1083.0f, 65.0f, 773.0f, 1.0f},
        {-1075.0f, 65.0f, 519.0f, 1.0f},
        {-1040.0f, 498.0f, 182.0f, 1.0f},
        {-1100.0f, 252.0f, 190.0f, 1.0f},
        {-1042.0f, 62.0f, -34.0f, 1.0f},
        {-1043.0f, 576.0f, -370.0f, 1.0f},
        {-1035.0f, 239.0f, -486.0f, 1.0f},
        {-1098.0f, 78.0f, -954.0f, 1.0f},
        {-579.0f, 589.0f, 1008.0f, 1.0f},
    };
    unsigned char i;
    classPLAYER * pPl;
    float distance;
    sceVu0FVECTOR pl_pos;

    pPl = Work_man.get_pl_work_adr(0, 0);
    if (rno == 0) {
        for (i = 0; i < 19; i++) {
            torch_state[i] = -1;
        }
    }
    for (i = 0; i < 19; i++) {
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
