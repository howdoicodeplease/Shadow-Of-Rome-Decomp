// Recovered from area043.cpp: Torch_SE_Controler_043 at 0x314ea0, 560 bytes.
// torch fire sounds for area 043

// Recovered from area043.cpp: Torch_SE_Controler_043 at 0x314ea0, 560 bytes.

#ifndef RECOVERED_TORCH_SE_CONTROLER_043_CPP
#define RECOVERED_TORCH_SE_CONTROLER_043_CPP

// Same torch template as Torch_SE_Controler_010, for the 9 torches of
// area 043. Keeps a looping fire sound on each torch while the listener is
// within 700 units and kills it when the listener moves away. Starting the
// area (rno 0) also stops every torch sound.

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
extern signed char torch_state[9];
extern unsigned char se_no __attribute__((section(".sdata")));

void Torch_SE_Controler_043(int rno)
{
    float torch_pos[9][4] __attribute__((aligned(16))) = {
        {-13.0f, -111.0f, -1733.0f, 1.0f},
        {-383.0f, -110.0f, -1733.0f, 1.0f},
        {-241.0f, 168.0f, 436.0f, 1.0f},
        {-460.0f, 170.0f, 436.0f, 1.0f},
        {360.0f, -170.0f, -486.0f, 1.0f},
        {351.0f, -170.0f, -805.0f, 1.0f},
        {-19.0f, -170.0f, -1200.0f, 1.0f},
        {-364.0f, -170.0f, -1203.0f, 1.0f},
        {-968.0f, -170.0f, -872.0f, 1.0f},
    };
    unsigned char i;
    classPLAYER * pPl;
    float distance;
    sceVu0FVECTOR pl_pos;

    pPl = Work_man.get_pl_work_adr(0, 0);
    if (rno == 0) {
        for (i = 0; i < 9; i++) {
            torch_state[i] = -1;
            Se_kill(0x20c00, 0x433 + i);
        }
    }
    for (i = 0; i < 9; i++) {
        Vu0CopyVector(pl_pos, Snd.mpListen_pos);
        pl_pos[3] = 1.0f;
        distance = Fpu_distance(pl_pos, torch_pos[i]);
        if (distance < 700.0f) {
            if (torch_state[i] != -1) {
                se_call((torch_state[i] << 24) | 0x20c00, 0x433 + i, torch_pos[i], 4, 0, 0);
            } else {
                se_call((se_no << 24) | 0x20c00, 0x433 + i, torch_pos[i], 0, 0, 0);
                torch_state[i] = se_no;
                if (++se_no >= 8) {
                    se_no = 0;
                }
            }
        } else {
            Se_kill((torch_state[i] << 24) | 0x20c00, 0x433 + i);
            torch_state[i] = -1;
        }
    }
}

#endif
