// Recovered from area0bd.cpp: Torch_SE_Controler_0bd at 0x3ebe90, 568 bytes.

#ifndef RECOVERED_TORCH_SE_CONTROLER_0BD_CPP
#define RECOVERED_TORCH_SE_CONTROLER_0BD_CPP

// Recovered from ?: Torch_SE_Controler_0bd at 0x3ebe90, 568 bytes.
// torch template (see Torch_SE_Controler_011). Keeps a looping fire sound on
// each of the 16 torches while the listener is within 700 units, and kills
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
extern signed char torch_state[16];
extern unsigned char se_no __attribute__((section(".sdata")));

void Torch_SE_Controler_0bd(int rno)
{
    float torch_pos[16][4] __attribute__((aligned(16))) = {
        {1090.0f, -284.0f, 711.0f, 1.0f},
        {1090.0f, -285.0f, 1117.0f, 1.0f},
        {1128.0f, 260.0f, 916.0f, 1.0f},
        {1128.0f, 260.0f, 0.0f, 1.0f},
        {940.0f, -353.0f, -382.0f, 1.0f},
        {745.0f, -355.0f, -382.0f, 1.0f},
        {943.0f, -354.0f, -513.0f, 1.0f},
        {746.0f, -354.0f, -513.0f, 1.0f},
        {874.0f, -276.0f, -1063.0f, 1.0f},
        {556.0f, -276.0f, -1062.0f, 1.0f},
        {239.0f, -276.0f, -1063.0f, 1.0f},
        {-83.0f, -276.0f, -1062.0f, 1.0f},
        {-400.0f, -276.0f, -1063.0f, 1.0f},
        {-537.0f, -365.0f, -510.0f, 1.0f},
        {-537.0f, -365.0f, -732.0f, 1.0f},
        {359.0f, -1.0f, 712.0f, 1.0f},
    };
    unsigned char i;
    classPLAYER * pPl;
    float distance;
    sceVu0FVECTOR pl_pos;

    pPl = Work_man.get_pl_work_adr(0, 0);
    if (rno == 0) {
        for (i = 0; i < 16; i++) {
            torch_state[i] = -1;
            Se_kill(0x20c00, 0xbd0 + i);
        }
    }
    for (i = 0; i < 16; i++) {
        Vu0CopyVector(pl_pos, Snd.mpListen_pos);
        pl_pos[3] = 1.0f;
        distance = Fpu_distance(pl_pos, torch_pos[i]);
        if (distance < 700.0f) {
            if (torch_state[i] != -1) {
                se_call((torch_state[i] << 24) | 0x20c00, 0xbd0 + i, torch_pos[i], 4, 0, 0);
            } else {
                se_call((se_no << 24) | 0x20c00, 0xbd0 + i, torch_pos[i], 0, 0, 0);
                torch_state[i] = se_no;
                if (++se_no >= 8) {
                    se_no = 0;
                }
            }
        } else {
            Se_kill((torch_state[i] << 24) | 0x20c00, 0xbd0 + i);
            torch_state[i] = -1;
        }
    }
}

#endif
