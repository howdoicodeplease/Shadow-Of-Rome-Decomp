// Recovered from area025.cpp: Torch_SE_Controler_025 at 0x37ae70, 552 bytes.
// torch fire-sound controller

#ifndef RECOVERED_TORCH_SE_CONTROLER_025_CPP
#define RECOVERED_TORCH_SE_CONTROLER_025_CPP

// Recovered from area025.cpp: Torch_SE_Controler_025 at 0x37ae70,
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

void Torch_SE_Controler_025(int rno)
{
    float torch_pos[20][4] __attribute__((aligned(16))) = {
        {-272.7900085449219f, 514.9000244140625f, 700.75f, 1.0f},
        {501.6600036621094f, 260.6000061035156f, 895.25f, 1.0f},
        {501.6600036621094f, 206.60000610351562f, 655.25f, 1.0f},
        {1013.0900268554688f, 143.83999633789062f, -2522.219970703125f, 1.0f},
        {1205.0f, 143.83999633789062f, -2522.219970703125f, 1.0f},
        {3711.070068359375f, 206.22999572753906f, 1020.260009765625f, 1.0f},
        {3246.070068359375f, 206.22999572753906f, 1020.260009765625f, 1.0f},
        {2061.0f, 168.22999572753906f, 1022.260009765625f, 1.0f},
        {2061.0f, 168.22999572753906f, 1231.260009765625f, 1.0f},
        {4308.39013671875f, 143.75f, -185.77999877929688f, 1.0f},
        {4308.39013671875f, 143.75f, 9.220000267028809f, 1.0f},
        {920.7100219726562f, 154.82000732421875f, -321.2699890136719f, 1.0f},
        {920.7100219726562f, 154.82000732421875f, -1907.27001953125f, 1.0f},
        {1784.7099609375f, 154.82000732421875f, -1405.27001953125f, 1.0f},
        {2102.7099609375f, 154.82000732421875f, -1055.27001953125f, 1.0f},
        {3397.7099609375f, 154.82000732421875f, -1055.27001953125f, 1.0f},
        {3435.7099609375f, 154.82000732421875f, 137.0f, 1.0f},
        {1835.0f, 154.82000732421875f, 137.0f, 1.0f},
        {4332.7099609375f, 154.82000732421875f, -2583.0f, 1.0f},
        {5160.7099609375f, 154.82000732421875f, -1614.0f, 1.0f},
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
                se_call((torch_state[i] << 24) | 0x20c00, 0x252 + i, torch_pos[i], 4, 0, 0);
            } else {
                se_call((se_no << 24) | 0x20c00, 0x252 + i, torch_pos[i], 0, 0, 0);
                torch_state[i] = se_no;
                if (++se_no >= 8) {
                    se_no = 0;
                }
            }
        } else {
            Se_kill((torch_state[i] << 24) | 0x20c00, 0x252 + i);
            torch_state[i] = -1;
        }
    }
}

#endif
