// Recovered from area0f3.cpp: Torch_SE_Controler_0f3_49 at 0x3fe5b0, 552 bytes.
// torch fire-sound controller

#ifndef RECOVERED_TORCH_SE_CONTROLER_0F3_49_CPP
#define RECOVERED_TORCH_SE_CONTROLER_0F3_49_CPP

// Recovered from area0f3.cpp: Torch_SE_Controler_0f3_49 at 0x3fe5b0,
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
extern signed char torch_state[30];
extern unsigned char se_no __attribute__((section(".sdata")));

void Torch_SE_Controler_0f3_49(int rno)
{
    float torch_pos[30][4] __attribute__((aligned(16))) = {
        {1870.0f, 40.0f, -8480.0f, 1.0f},
        {1950.0f, 40.0f, -7730.0f, 1.0f},
        {910.0f, 50.0f, -7931.0f, 1.0f},
        {670.0f, 43.0f, -7711.0f, 1.0f},
        {250.0f, 107.0f, -7690.0f, 1.0f},
        {720.0f, 50.0f, -7020.0f, 1.0f},
        {760.0f, 40.0f, -5170.0f, 1.0f},
        {697.0f, 40.0f, -4520.0f, 1.0f},
        {279.0f, 50.0f, -4075.0f, 1.0f},
        {2060.0f, 45.0f, -1890.0f, 1.0f},
        {2400.0f, 113.0f, -3342.0f, 1.0f},
        {2570.0f, 29.0f, -4150.0f, 1.0f},
        {2620.0f, 40.0f, -2820.0f, 1.0f},
        {3080.0f, 25.0f, -1800.0f, 1.0f},
        {3800.0f, 40.0f, -1650.0f, 1.0f},
        {4839.0f, 28.0f, -1830.0f, 1.0f},
        {5160.0f, 14.0f, -2620.0f, 1.0f},
        {4955.0f, 25.0f, -2958.0f, 1.0f},
        {1182.0f, 43.0f, -4024.0f, 1.0f},
        {5750.0f, 130.0f, -4140.0f, 1.0f},
        {5573.0f, 200.0f, -4060.0f, 1.0f},
        {5758.0f, 100.0f, -5103.0f, 1.0f},
        {6439.0f, 24.0f, -5752.0f, 1.0f},
        {6460.0f, 33.0f, -6030.0f, 1.0f},
        {5550.0f, 24.0f, -6580.0f, 1.0f},
        {5690.0f, 29.0f, -7850.0f, 1.0f},
        {4400.0f, 40.0f, -7810.0f, 1.0f},
        {2320.0f, 30.0f, -7450.0f, 1.0f},
        {6340.0f, 25.0f, -8260.0f, 1.0f},
        {4095.0f, 124.0f, -956.0f, 1.0f},
    };
    unsigned char i;
    classPLAYER * pPl;
    float distance;
    sceVu0FVECTOR pl_pos;

    pPl = Work_man.get_pl_work_adr(0, 0);
    if (rno == 0) {
        for (i = 0; i < 30; i++) {
            torch_state[i] = -1;
        }
    }
    for (i = 0; i < 30; i++) {
        Vu0CopyVector(pl_pos, Snd.mpListen_pos);
        pl_pos[3] = 1.0f;
        distance = Fpu_distance(pl_pos, torch_pos[i]);
        if (distance < 700.0f) {
            if (torch_state[i] != -1) {
                se_call((torch_state[i] << 24) | 0x490c00, 0xf31 + i, torch_pos[i], 4, 0, 0);
            } else {
                se_call((se_no << 24) | 0x490c00, 0xf31 + i, torch_pos[i], 0, 0, 0);
                torch_state[i] = se_no;
                if (++se_no >= 8) {
                    se_no = 0;
                }
            }
        } else {
            Se_kill((torch_state[i] << 24) | 0x490c00, 0xf31 + i);
            torch_state[i] = -1;
        }
    }
}

#endif
