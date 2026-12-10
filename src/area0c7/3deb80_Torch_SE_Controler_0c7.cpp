// Recovered from area0c7.cpp: Torch_SE_Controler_0c7 at 0x3deb80, 552 bytes.
// torch template (see Torch_SE_Controler_011)

#ifndef RECOVERED_TORCH_SE_CONTROLER_0C7_CPP
#define RECOVERED_TORCH_SE_CONTROLER_0C7_CPP

// Recovered from area0c7.cpp: Torch_SE_Controler_0c7 at 0x3deb80,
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
extern signed char torch_state[20];
extern unsigned char se_no __attribute__((section(".sdata")));

void Torch_SE_Controler_0c7(int rno)
{
    float torch_pos[20][4] __attribute__((aligned(16))) = {
        {651.0f, -25.0f, 6569.0f, 1.0f},
        {769.0f, -66.0f, 5756.0f, 1.0f},
        {841.0f, -66.0f, 5264.0f, 1.0f},
        {-568.0f, -25.0f, 6429.0f, 1.0f},
        {-451.0f, -70.0f, 5624.0f, 1.0f},
        {-375.0f, -70.0f, 5130.0f, 1.0f},
        {468.0f, 245.0f, 3480.0f, 1.0f},
        {-209.0f, -49.0f, 3430.0f, 1.0f},
        {363.0f, -83.0f, 2840.0f, 1.0f},
        {715.0f, -83.0f, 2480.0f, 1.0f},
        {1260.0f, -49.0f, 1925.0f, 1.0f},
        {1815.0f, -83.0f, 1357.0f, 1.0f},
        {2171.0f, -83.0f, 996.0f, 1.0f},
        {-1170.0f, -49.0f, 2473.0f, 1.0f},
        {-599.0f, -83.0f, 1894.0f, 1.0f},
        {-252.0f, -83.0f, 1534.0f, 1.0f},
        {290.0f, -49.0f, 975.0f, 1.0f},
        {853.0f, -83.0f, 404.0f, 1.0f},
        {1207.0f, -83.0f, 50.0f, 1.0f},
        {2958.0f, 260.0f, -770.0f, 1.0f},
    };
    unsigned char i;
    classPLAYER * pPl;
    float distance;
    sceVu0FVECTOR pl_pos;

    pPl = Work_man.get_pl_work_adr(0, 0);
    if (rno == 0) {
        for (i = 0; i < 20; i++) {
            torch_state[i] = -1;
        }
    }
    for (i = 0; i < 20; i++) {
        Vu0CopyVector(pl_pos, Snd.mpListen_pos);
        pl_pos[3] = 1.0f;
        distance = Fpu_distance(pl_pos, torch_pos[i]);
        if (distance < 700.0f) {
            if (torch_state[i] != -1) {
                se_call((torch_state[i] << 24) | 0x20c00, 0xc72 + i, torch_pos[i], 4, 0, 0);
            } else {
                se_call((se_no << 24) | 0x20c00, 0xc72 + i, torch_pos[i], 0, 0, 0);
                torch_state[i] = se_no;
                if (++se_no >= 8) {
                    se_no = 0;
                }
            }
        } else {
            Se_kill((torch_state[i] << 24) | 0x20c00, 0xc72 + i);
            torch_state[i] = -1;
        }
    }
}

#endif
