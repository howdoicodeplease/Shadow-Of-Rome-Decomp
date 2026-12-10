// Recovered from area0c7.cpp: Torch_SE_Controler_0c7_49 at 0x3de950, 552 bytes.
// torch template (see Torch_SE_Controler_011)

#ifndef RECOVERED_TORCH_SE_CONTROLER_0C7_49_CPP
#define RECOVERED_TORCH_SE_CONTROLER_0C7_49_CPP

// Recovered from area0c7.cpp: Torch_SE_Controler_0c7_49 at 0x3de950,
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
extern signed char torch_state[12];
extern unsigned char se_no __attribute__((section(".sdata")));

void Torch_SE_Controler_0c7_49(int rno)
{
    float torch_pos[12][4] __attribute__((aligned(16))) = {
        {-40.0f, -5.0f, 6340.0f, 1.0f},
        {500.0f, 5.0f, 5750.0f, 1.0f},
        {-182.0f, 6.0f, 5700.0f, 1.0f},
        {597.0f, -7.0f, 4756.0f, 1.0f},
        {660.0f, 10.0f, 5110.0f, 1.0f},
        {357.0f, 33.0f, 4016.0f, 1.0f},
        {538.0f, 33.0f, 4106.0f, 1.0f},
        {-820.0f, -90.0f, 2650.0f, 1.0f},
        {-414.0f, -80.0f, 2320.0f, 1.0f},
        {-105.0f, -50.0f, 1860.0f, 1.0f},
        {2030.0f, 20.0f, 740.0f, 1.0f},
        {1430.0f, 5.0f, 340.0f, 1.0f},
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
        if (distance < 700.0f) {
            if (torch_state[i] != -1) {
                se_call((torch_state[i] << 24) | 0x490c00, 0xc90 + i, torch_pos[i], 4, 0, 0);
            } else {
                se_call((se_no << 24) | 0x490c00, 0xc90 + i, torch_pos[i], 0, 0, 0);
                torch_state[i] = se_no;
                if (++se_no >= 8) {
                    se_no = 0;
                }
            }
        } else {
            Se_kill((torch_state[i] << 24) | 0x490c00, 0xc90 + i);
            torch_state[i] = -1;
        }
    }
}

#endif
