// Recovered from area042.cpp: Torch_SE_Controler_042 at 0x312440, 560 bytes.
// torch fire sounds for area 042

// Recovered from area042.cpp: Torch_SE_Controler_042 at 0x312440, 560 bytes.

#ifndef RECOVERED_TORCH_SE_CONTROLER_042_CPP
#define RECOVERED_TORCH_SE_CONTROLER_042_CPP

// Same torch template as Torch_SE_Controler_010, for the 21 torches of
// area 042. Keeps a looping fire sound on each torch while the listener is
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
extern signed char torch_state[21];
extern unsigned char se_no __attribute__((section(".sdata")));

void Torch_SE_Controler_042(int rno)
{
    float torch_pos[21][4] __attribute__((aligned(16))) = {
        {2630.0f, 130.0f, -638.0f, 1.0f},
        {1846.0f, 128.0f, 1446.0f, 1.0f},
        {1693.0f, 128.0f, 1263.0f, 1.0f},
        {1408.0f, 75.0f, 1807.0f, 1.0f},
        {891.0f, 128.0f, 2169.0f, 1.0f},
        {753.0f, 128.0f, 1967.0f, 1.0f},
        {-739.0f, 128.0f, 2328.0f, 1.0f},
        {-707.0f, 127.0f, 1488.0f, 1.0f},
        {-2012.0f, 128.0f, 1161.0f, 1.0f},
        {-2390.0f, 128.0f, -141.0f, 1.0f},
        {-3140.0f, 128.0f, 1124.0f, 1.0f},
        {-2914.0f, 128.0f, 540.0f, 1.0f},
        {-1560.0f, 129.0f, -544.0f, 1.0f},
        {122.0f, 128.0f, -1655.0f, 1.0f},
        {-233.0f, 128.0f, -2392.0f, 1.0f},
        {236.0f, 128.0f, -2360.0f, 1.0f},
        {-438.0f, 170.0f, -2703.0f, 1.0f},
        {-438.0f, 170.0f, -3196.0f, 1.0f},
        {-1591.0f, 128.0f, 584.0f, 1.0f},
        {1367.0f, 128.0f, 927.0f, 1.0f},
        {1290.0f, 128.0f, -1500.0f, 1.0f},
    };
    unsigned char i;
    classPLAYER * pPl;
    float distance;
    sceVu0FVECTOR pl_pos;

    pPl = Work_man.get_pl_work_adr(0, 0);
    if (rno == 0) {
        for (i = 0; i < 21; i++) {
            torch_state[i] = -1;
            Se_kill(0x20c00, 0x425 + i);
        }
    }
    for (i = 0; i < 21; i++) {
        Vu0CopyVector(pl_pos, Snd.mpListen_pos);
        pl_pos[3] = 1.0f;
        distance = Fpu_distance(pl_pos, torch_pos[i]);
        if (distance < 700.0f) {
            if (torch_state[i] != -1) {
                se_call((torch_state[i] << 24) | 0x20c00, 0x425 + i, torch_pos[i], 4, 0, 0);
            } else {
                se_call((se_no << 24) | 0x20c00, 0x425 + i, torch_pos[i], 0, 0, 0);
                torch_state[i] = se_no;
                if (++se_no >= 8) {
                    se_no = 0;
                }
            }
        } else {
            Se_kill((torch_state[i] << 24) | 0x20c00, 0x425 + i);
            torch_state[i] = -1;
        }
    }
}

#endif
