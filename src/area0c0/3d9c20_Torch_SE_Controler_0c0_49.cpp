// Recovered from area0c0.cpp: Torch_SE_Controler_0c0_49 at 0x3d9c20, 544 bytes.
// torch template (see Torch_SE_Controler_011)

#ifndef RECOVERED_TORCH_SE_CONTROLER_0C0_49_CPP
#define RECOVERED_TORCH_SE_CONTROLER_0C0_49_CPP

// Recovered from area0c0.cpp: Torch_SE_Controler_0c0_49 at 0x3d9c20,
// 544 bytes. Keeps a looping fire sound on each torch while the listener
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
extern signed char torch_state[19];
extern unsigned char se_no __attribute__((section(".sdata")));

void Torch_SE_Controler_0c0_49(int rno)
{
    float torch_pos[19][4] __attribute__((aligned(16))) = {
        {2433.0f, 26.0f, 190.0f, 1.0f},
        {2427.0f, 19.0f, 442.0f, 1.0f},
        {2302.0f, 24.0f, 304.0f, 1.0f},
        {-13.0f, 27.0f, 315.0f, 1.0f},
        {-247.0f, 23.0f, 248.0f, 1.0f},
        {1654.0f, 373.0f, 944.0f, 1.0f},
        {1383.0f, 370.0f, 931.0f, 1.0f},
        {-855.0f, 654.0f, 667.0f, 1.0f},
        {-1220.0f, 657.0f, 653.0f, 1.0f},
        {-1436.0f, 45.0f, 578.0f, 1.0f},
        {1387.0f, 305.0f, -149.0f, 1.0f},
        {1161.0f, 239.0f, -149.0f, 1.0f},
        {680.0f, 299.0f, -159.0f, 1.0f},
        {560.0f, 241.0f, -149.0f, 1.0f},
        {-1571.0f, 634.0f, -875.0f, 1.0f},
        {-1501.0f, 961.0f, -1265.0f, 1.0f},
        {-1530.0f, 472.0f, -26.0f, 1.0f},
        {-1530.0f, 472.0f, -226.0f, 1.0f},
        {632.0f, 40.0f, 844.0f, 1.0f},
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
