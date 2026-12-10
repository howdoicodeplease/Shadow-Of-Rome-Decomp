// Recovered from area102.cpp: RoundEdge_SE_Controler_102 at 0x37b9b0, 796 bytes.
// round-edge sounds for area 102

// Recovered from area102.cpp: RoundEdge_SE_Controler_102 at 0x37b9b0, 796 bytes.
// Same template as RoundEdge_SE_Controler_102, for up to 3 round-edge
// objects (id 73): keeps a sound on each live one while the listener is
// within 1500 units and kills it when the object dies or is out of range.
// Starting the area (rno 0) only clears the slots.

#ifndef RECOVERED_ROUNDEDGE_SE_CONTROLER_102_CPP
#define RECOVERED_ROUNDEDGE_SE_CONTROLER_102_CPP

#include "include/vu0.h"

class classPLAYER;

class classOM {
public:
    unsigned char mFlag;            // +0x0
    unsigned char _pad_1;
    unsigned char mId;              // +0x2
    unsigned char _pad_3[0x90 - 3];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x382 - 0xa0];
    short mLife;                    // +0x382
};

struct WORK_MAN_LIST {
    WORK_MAN_LIST *next;            // +0x0
    classOM *pChar;                 // +0x4
};

class classWORK_MAN {
public:
    WORK_MAN_LIST *mpList[16];
};

class classSNDSYS {
public:
    unsigned char _pad_0[0x3160];
    float * mpListen_pos; // +0x3160
};

extern classWORK_MAN Work_man;
extern classSNDSYS Snd;

extern "C" classPLAYER * get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" void secall_clear(unsigned char);
extern "C" void Se_kill(unsigned int, unsigned int);
extern "C" float Fpu_distance(float *, float *);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

extern signed char roundedge_state[3] __attribute__((section(".sdata")));
extern classOM * roundedge_addr[3];
extern unsigned char se_no __attribute__((section(".sdata")));

void RoundEdge_SE_Controler_102(int rno)
{
    unsigned char i;
    classPLAYER * pPl;
    float distance;
    sceVu0FVECTOR pl_pos;
    WORK_MAN_LIST * pList;
    classOM * pOm;
    unsigned int se_cnt;

    pPl = get_pl_work_adr(&Work_man, 0, 0);
    if (rno == 0) {
        for (i = 0; i < 3; i++) {
            roundedge_state[i] = -1;
            roundedge_addr[i] = 0;
        }
    }
    se_cnt = 3;
    pList = Work_man.mpList[8];
    while (pList) {
        pOm = pList->pChar;
        if (pOm->mId == 73 && (pOm->mFlag & 4)) {
        for (i = 0; i < 3; i++) {
            if (roundedge_addr[i] == 0) se_cnt = i;
            if (pOm == roundedge_addr[i]) break;
        }
        if (pOm->mLife <= 0) {
            if (i != 3) {
                Se_kill((roundedge_state[i] << 24) | 0x490b00, (unsigned int)pOm);
                roundedge_state[i] = -1;
                roundedge_addr[i] = 0;
            }
            pList = pList->next;
            continue;
        }
        Vu0CopyVector(pl_pos, Snd.mpListen_pos);
        pl_pos[3] = 1.0f;
        distance = Fpu_distance(pl_pos, pOm->mPos);
        if (distance < 1500.0f) {
            if (i == 3) {
                if (se_cnt != 3) {
                    se_call((se_no << 24) | 0x490b00, (unsigned int)pOm, pOm->mPos, 0, 0, 0);
                    roundedge_state[se_cnt] = se_no;
                    roundedge_addr[se_cnt] = pOm;
                    se_no += 3;
                    if (se_no >= 17) se_no = 8;
                }
            } else {
                se_call((roundedge_state[i] << 24) | 0x490b00, (unsigned int)pOm, pOm->mPos, 4, 0, 0);
            }
        } else if (i != 3) {
            Se_kill((roundedge_state[i] << 24) | 0x490b00, (unsigned int)pOm);
            roundedge_state[i] = -1;
            roundedge_addr[i] = 0;
        }
        }
        pList = pList->next;
    }
}

#endif
