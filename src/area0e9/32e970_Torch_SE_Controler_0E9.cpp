// Recovered from area0e9.cpp: Torch_SE_Controler_0E9 at 0x32e970, 544 bytes.
// torch template (see Torch_SE_Controler_011)

#ifndef RECOVERED_TORCH_SE_CONTROLER_0E9_CPP
#define RECOVERED_TORCH_SE_CONTROLER_0E9_CPP

// Recovered from area0e9.cpp: Torch_SE_Controler_0E9 at 0x32e970,
// 544 bytes. Keeps a looping fire sound on each torch while the listener
// is within 400 units, and kills it when the listener moves away. Each
// torch takes the next sound slot (16 to 23) when its sound starts.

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

void Torch_SE_Controler_0E9(int rno)
{
    float torch_pos[6][4] __attribute__((aligned(16))) = {
        {-822.8800048828125f, 94.5999984741211f, 189.91000366210938f, 1.0f},
        {576.1199951171875f, 95.5999984741211f, -192.08999633789062f, 1.0f},
        {761.1199951171875f, 93.5999984741211f, 995.9099731445312f, 1.0f},
        {927.1199951171875f, 93.5999984741211f, 1004.9099731445312f, 1.0f},
        {307.1199951171875f, 93.5999984741211f, 1497.9100341796875f, 1.0f},
        {51.119998931884766f, 95.5999984741211f, 1342.9100341796875f, 1.0f},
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
        if (distance < 400.0f) {
            if (torch_state[i] != -1) {
                se_call((torch_state[i] << 24) | 0x20c00, 0xe92 + i, torch_pos[i], 4, 0, 0);
            } else {
                se_call((se_no << 24) | 0x20c00, 0xe92 + i, torch_pos[i], 0, 0, 0);
                torch_state[i] = se_no;
                if (++se_no >= 24) {
                    se_no = 16;
                }
            }
        } else {
            Se_kill((torch_state[i] << 24) | 0x20c00, 0xe92 + i);
            torch_state[i] = -1;
        }
    }
}

#endif
