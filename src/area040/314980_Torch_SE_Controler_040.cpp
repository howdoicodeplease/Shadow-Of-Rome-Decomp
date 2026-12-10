// Recovered from area040.cpp: Torch_SE_Controler_040 at 0x314980, 552 bytes.
// torch template (see Torch_SE_Controler_011)

#ifndef RECOVERED_TORCH_SE_CONTROLER_040_CPP
#define RECOVERED_TORCH_SE_CONTROLER_040_CPP

// Recovered from area040.cpp: Torch_SE_Controler_040 at 0x314980,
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
extern signed char torch_state[24];
extern unsigned char se_no __attribute__((section(".sdata")));

void Torch_SE_Controler_040(int rno)
{
    float torch_pos[24][4] __attribute__((aligned(16))) = {
        {-1462.280029296875f, 126.0f, -152.91000366210938f, 1.0f},
        {-1644.280029296875f, 127.0f, -2628.909912109375f, 1.0f},
        {-1195.280029296875f, 182.0f, -1997.9100341796875f, 1.0f},
        {-875.280029296875f, 180.0f, -2050.909912109375f, 1.0f},
        {-379.2799987792969f, 185.0f, -2699.909912109375f, 1.0f},
        {-24.280000686645508f, 185.0f, -2704.909912109375f, 1.0f},
        {-116.27999877929688f, 280.0f, -1677.9100341796875f, 1.0f},
        {115.72000122070312f, 280.0f, -1677.9100341796875f, 1.0f},
        {648.719970703125f, 126.0f, -2078.909912109375f, 1.0f},
        {1304.719970703125f, 125.0f, -1695.9100341796875f, 1.0f},
        {1344.719970703125f, 126.0f, -1519.9100341796875f, 1.0f},
        {-468.2799987792969f, 166.0f, -507.9100036621094f, 1.0f},
        {-305.2799987792969f, 166.0f, -372.9100036621094f, 1.0f},
        {-106.27999877929688f, 166.0f, -299.9100036621094f, 1.0f},
        {303.7200012207031f, 166.0f, -371.9100036621094f, 1.0f},
        {466.7200012207031f, 166.0f, -506.9100036621094f, 1.0f},
        {1783.719970703125f, 282.0f, -1972.9100341796875f, 1.0f},
        {1783.719970703125f, 280.0f, -1827.9100341796875f, 1.0f},
        {1783.719970703125f, 278.0f, -1172.9100341796875f, 1.0f},
        {1783.719970703125f, 281.0f, -1027.9100341796875f, 1.0f},
        {1783.719970703125f, 279.0f, -371.9100036621094f, 1.0f},
        {1783.719970703125f, 277.0f, -227.91000366210938f, 1.0f},
        {1783.719970703125f, 272.0f, 427.0899963378906f, 1.0f},
        {1783.719970703125f, 276.0f, 571.0900268554688f, 1.0f},
    };
    unsigned char i;
    classPLAYER * pPl;
    float distance;
    sceVu0FVECTOR pl_pos;

    pPl = Work_man.get_pl_work_adr(0, 0);
    if (rno == 0) {
        for (i = 0; i < 24; i++) {
            torch_state[i] = -1;
        }
    }
    for (i = 0; i < 24; i++) {
        Vu0CopyVector(pl_pos, Snd.mpListen_pos);
        pl_pos[3] = 1.0f;
        distance = Fpu_distance(pl_pos, torch_pos[i]);
        if (distance < 700.0f) {
            if (torch_state[i] != -1) {
                se_call((torch_state[i] << 24) | 0x20c00, 0x402 + i, torch_pos[i], 4, 0, 0);
            } else {
                se_call((se_no << 24) | 0x20c00, 0x402 + i, torch_pos[i], 0, 0, 0);
                torch_state[i] = se_no;
                if (++se_no >= 8) {
                    se_no = 0;
                }
            }
        } else {
            Se_kill((torch_state[i] << 24) | 0x20c00, 0x402 + i);
            torch_state[i] = -1;
        }
    }
}

#endif
