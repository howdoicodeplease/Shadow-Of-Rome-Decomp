// Recovered from area0c5.cpp: Torch_SE_Controler_0c5 at 0x398480, 552 bytes.
// torch fire-sound controller

#ifndef RECOVERED_TORCH_SE_CONTROLER_0C5_CPP
#define RECOVERED_TORCH_SE_CONTROLER_0C5_CPP

// Recovered from area0c5.cpp: Torch_SE_Controler_0c5 at 0x398480,
// 552 bytes. Keeps a looping fire sound on each torch while the listener
// is within 700 units, and kills it when the listener moves away. Each
// torch takes the next sound slot (0 to 7) when its sound starts.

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

void Torch_SE_Controler_0c5(int rno)
{
    float torch_pos[10][4] __attribute__((aligned(16))) = {
        {1769.0f, -170.0f, 11578.0f, 1.0f},
        {1492.0f, -170.0f, 10557.0f, 1.0f},
        {1117.0f, -110.0f, 9356.0f, 1.0f},
        {903.0f, -170.0f, 8490.0f, 1.0f},
        {751.0f, -170.0f, 7961.0f, 1.0f},
        {2889.0f, -170.0f, 11251.0f, 1.0f},
        {2601.0f, -170.0f, 10238.0f, 1.0f},
        {2268.0f, -110.0f, 9025.0f, 1.0f},
        {2020.0f, -170.0f, 8170.0f, 1.0f},
        {1869.0f, -170.0f, 7640.0f, 1.0f},
    };
    unsigned char i;
    classPLAYER * pPl;
    float distance;
    sceVu0FVECTOR pl_pos;

    pPl = Work_man.get_pl_work_adr(0, 0);
    if (rno == 0) {
        for (i = 0; i < 10; i++) {
            torch_state[i] = -1;
        }
    }
    for (i = 0; i < 10; i++) {
        Vu0CopyVector(pl_pos, Snd.mpListen_pos);
        pl_pos[3] = 1.0f;
        distance = Fpu_distance(pl_pos, torch_pos[i]);
        if (distance < 700.0f) {
            if (torch_state[i] != -1) {
                se_call((torch_state[i] << 24) | 0x20c00, 0xc50 + i, torch_pos[i], 4, 0, 0);
            } else {
                se_call((se_no << 24) | 0x20c00, 0xc50 + i, torch_pos[i], 0, 0, 0);
                torch_state[i] = se_no;
                if (++se_no >= 8) {
                    se_no = 0;
                }
            }
        } else {
            Se_kill((torch_state[i] << 24) | 0x20c00, 0xc50 + i);
            torch_state[i] = -1;
        }
    }
}

#endif
