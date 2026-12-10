// Recovered from em2e.cpp: em2e_set_bird at 0x3730c0, 800 bytes.

// Recovered from em2e.cpp: em2e_set_bird at 0x3730c0, 800 bytes.
// Sends a bird in for enemy 2e. It counts the pole objects still standing
// and clears the bird flag when none are. Type 0 with no flag does nothing,
// and so does a scene that already has six birds alive. Otherwise it tries
// up to nine spawn points in turn (240 or 300 units up), taking the first
// one outside the view. When one is found it spawns a bird of the given type
// there and registers it with the enemy manager. Returns 1 when a bird was
// set.

#ifndef RECOVERED_EM2E_SET_BIRD_CPP
#define RECOVERED_EM2E_SET_BIRD_CPP

#include "include/vu0.h"

class classOBJ_MODEL;

class classOM {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x2e2];
    short mLife;                    // +0x382
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x11];
    unsigned char mType;            // +0x11
    unsigned char _pad_12[0x37e];
    sceVu0FVECTOR mPos_set;         // +0x390
    unsigned char _pad_3a0[0xb0];
    unsigned char m450;             // +0x450
    unsigned char m451;             // +0x451
};

class classWORK_MAN {
public:
    classOBJ_MODEL *set_no_work_get(int type, unsigned int set_no);
    void *malloc(unsigned int, unsigned int, unsigned int, unsigned int);
};

class classENEMY_MAN {
public:
    int scene_set_num_get(int);
    int scene_vanish_cnt_get(int);
    void set_num_entry(classEMNPC_CORE *);
    void live_num_entry(classEMNPC_CORE *);
};

struct EM2E_FREE {
    unsigned char _pad_0[0x2e];
    unsigned char mBird;            // +0x2e
    unsigned char _pad_2f[0x16];
    unsigned char mBird_no;         // +0x45
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x9a0];
    EM2E_FREE mFree;                // +0x9a0
};

extern unsigned int DAT_00473280[];
extern sceVu0FVECTOR DAT_004733e0[];
extern float DAT_004d3ab0[4][4];
extern classWORK_MAN DAT_004e69e0;
extern classENEMY_MAN DAT_004e7ce0;

static inline unsigned char em2e_pole_alive(classOM *pOm)
{
    unsigned char ret = 1;

    if (pOm != 0) {
        if (pOm->mLife <= 0) {
            ret = 0;
        }
    } else {
        ret = 0;
    }
    return ret;
}

static inline int em2e_pole_num_get(void)
{
    int pole_num;
    unsigned char i;

    pole_num = 0;
    for (i = 0; i < 7; i++) {
        if (em2e_pole_alive((classOM *)DAT_004e69e0.set_no_work_get(8, DAT_00473280[i]))) {
            pole_num = (signed char)(pole_num + 1);
        }
    }
    return pole_num;
}

unsigned char em2e_set_bird(classEMNPC_EX * pEm, unsigned char type)
{
    sceVu0FVECTOR pos;
    EM2E_FREE * pFree;
    classEMNPC_CORE * pEm2;
    int num;
    int camera_in;
    unsigned char i;
    unsigned char node_num;
    unsigned char result;

    pFree = &pEm->mFree;
    num = DAT_004e7ce0.scene_set_num_get(3);
    num -= DAT_004e7ce0.scene_vanish_cnt_get(3);
    if (em2e_pole_num_get() == 0) {
        pFree->mBird = 0;
    }
    if (pFree->mBird == 0 && type == 0) {
        return 0;
    }
    if (num > 5) {
        return 0;
    }
    node_num = 9;
    result = 0;
    for (i = 0; i < node_num; i++) {
        sceVu0CopyVector(pos, DAT_004733e0[pFree->mBird_no]);
        if (type == 1) {
            pos[1] += 240.0f;
        } else {
            pos[1] += 300.0f;
        }
        pos[3] = 100.0f;
        camera_in = Vu0ViewClipFlagNeg(DAT_004d3ab0, pos) & 0xf0;
        if (camera_in) {
            pos[3] = 1.0f;
            result = 1;
            i = node_num + 1;
        }
        pFree->mBird_no++;
        if (pFree->mBird_no >= node_num) {
            pFree->mBird_no = 0;
        }
    }
    if (result) {
        pEm2 = (classEMNPC_CORE *)DAT_004e69e0.malloc(2, 67, 0, 0);
        if (pEm2) {
            switch (type) {
            case 0:
                pEm2->mType = 0;
                break;
            case 1:
                pEm2->mType = 1;
                break;
            case 2:
                pEm2->mType = 2;
                break;
            }
            pEm2->m450 = 3;
            pEm2->m451 = 5;
            sceVu0CopyVector(pEm2->mPos_set, pos);
            DAT_004e7ce0.set_num_entry(pEm2);
            DAT_004e7ce0.live_num_entry(pEm2);
            return 1;
        }
    }
    return 0;
}

#endif
