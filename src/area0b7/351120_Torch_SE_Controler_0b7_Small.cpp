// Recovered from area0b7.cpp: Torch_SE_Controler_0b7_Small at 0x351120, 520 bytes.
// torch template; init kills nothing but clears the sound slots

#ifndef RECOVERED_TORCH_SE_CONTROLER_0B7_SMALL_CPP
#define RECOVERED_TORCH_SE_CONTROLER_0B7_SMALL_CPP

// Recovered from area0b7.cpp: Torch_SE_Controler_0b7_Small at 0x351120,
// 520 bytes. Keeps a looping fire sound on each torch while the listener
// is within 700 units, and kills it when the listener moves away. Each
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
void secall_clear(unsigned char type);
void Se_kill(unsigned int G_I_T_R, unsigned int dis_id);

// The original keeps these as statics of the function.
extern signed char torch_state[2] __attribute__((section(".sdata")));
extern unsigned char se_no __attribute__((section(".sdata")));

void Torch_SE_Controler_0b7_Small(int rno)
{
    float torch_pos[2][4] __attribute__((aligned(16))) = {
        {2112.0f, 147.0f, 644.0f, 1.0f},
        {2112.0f, 147.0f, 1063.0f, 1.0f},
    };
    unsigned char i;
    classPLAYER * pPl;
    float distance;
    sceVu0FVECTOR pl_pos;

    pPl = Work_man.get_pl_work_adr(0, 0);
    if (rno == 0) {
        for (i = 0; i < 2; i++) {
            torch_state[i] = -1;
        }
        secall_clear(1);
    }
    for (i = 0; i < 2; i++) {
        Vu0CopyVector(pl_pos, Snd.mpListen_pos);
        pl_pos[3] = 1.0f;
        distance = Fpu_distance(pl_pos, torch_pos[i]);
        if (distance < 700.0f) {
            if (torch_state[i] != -1) {
                se_call((torch_state[i] << 24) | 0x30c00, 0xb79 + i, torch_pos[i], 4, 0, 0);
            } else {
                se_call((se_no << 24) | 0x30c00, 0xb79 + i, torch_pos[i], 0, 0, 0);
                torch_state[i] = se_no;
                if (++se_no >= 24) {
                    se_no = 16;
                }
            }
        } else {
            Se_kill((torch_state[i] << 24) | 0x30c00, 0xb79 + i);
            torch_state[i] = -1;
        }
    }
}

#endif
