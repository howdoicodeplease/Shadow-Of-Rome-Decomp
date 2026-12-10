// Recovered from c_efc02_src.cpp: efc_con_set_pckt_gen_move_event at 0x191750, 2664 bytes.
// efc_con_set_pckt_gen_move_event

#ifndef RECOVERED_EFC_CON_SET_PCKT_GEN_MOVE_EVENT_CPP
#define RECOVERED_EFC_CON_SET_PCKT_GEN_MOVE_EVENT_CPP

// classEFC_CON_SET_GENERATOR_MAIN::efc_con_set_pckt_gen_move_event at
// 0x191750, 2664 bytes (c_efc02_src.icp). Per-frame update of a connected
// packet generator: follows its connect target, allocates its packet pool on
// the first frame, decides visibility, steps the colour table, runs the wait /
// emit / rest state machine (emitting keyframe, path or plain polygon packets
// by type), then moves every live packet through the type's mover.

#include "include/vu0.h"

class classEFC_SET_GENERATOR_MAIN;
class classEFFECT;

struct EFC_PCKT_SYS {
    unsigned char _pad_0;
};
typedef EFC_PCKT_SYS classEFC_PCKT_SYS;

struct EFC_PCKT_GEN_POLYGON {
    unsigned char _pad_0[0x51];
    unsigned char mFlag;           // +0x51
};

struct EFC_SET_DATA_GENERATOR {
    unsigned char _pad_0[0xd];
    unsigned char disp_mode;       // +0x0d
    unsigned char _pad_e;
    unsigned char disp_mask;       // +0x0f
    unsigned char _pad_10[0x2e - 0x10];
    unsigned short num;            // +0x2e
    unsigned short count;          // +0x30
    unsigned char _pad_32[6];
    unsigned short wait;           // +0x38
    unsigned short rest;           // +0x3a
    unsigned short interval;       // +0x3c
};

class classEFC_CON_SET_GENERATOR_MAIN {
public:
    unsigned char mNo0;            // +0x0
    unsigned char mNo1;            // +0x1
    unsigned char _pad_2;
    unsigned char mType;           // +0x3
    unsigned int mAttr;            // +0x4
    unsigned char _pad_8[8];
    unsigned short mStatus;        // +0x10
    unsigned char _pad_12[0x20 - 0x12];
    unsigned int mColor;           // +0x20
    unsigned char _pad_24[0x2c - 0x24];
    unsigned char mRno0;           // +0x2c
    unsigned char mMode;           // +0x2d
    unsigned char _pad_2e[0x38 - 0x2e];
    classEFC_PCKT_SYS * mpSys;     // +0x38
    unsigned char _pad_3c[4];
    void * mpConnect;              // +0x40
    unsigned char _pad_44[4];
    unsigned int mConnect_dir;     // +0x48
    unsigned char _pad_4c[4];
    sceVu0FVECTOR mPos;            // +0x50
    unsigned char _pad_60[0x30];
    EFC_SET_DATA_GENERATOR * mpData; // +0x90
    short mTimer;                  // +0x94
    short mInterval;               // +0x96
    unsigned char mCol_flag;       // +0x98
    unsigned char mCol_add;        // +0x99
    signed char mCol_wait;         // +0x9a
    unsigned char mCol_no;         // +0x9b
    unsigned int * mpCol_tbl;      // +0x9c
    unsigned char _pad_a0[2];
    unsigned short mCount;         // +0xa2
    unsigned char mConnect0;       // +0xa4
    unsigned char mConnect1;       // +0xa5
    unsigned char _pad_a6[4];
    unsigned short mAlive;         // +0xaa
    unsigned int efc_con_set_pckt_gen_move_event(void);
};

extern unsigned int DAT_004ea16c;
extern unsigned char DAT_004e74a5;

extern "C" unsigned int calc_efc_con_set_pos(classEFFECT *, unsigned char, unsigned char, float *);
extern "C" unsigned int calc_efc_set_connect_dir(classEFFECT *, unsigned char);
extern "C" unsigned int efc_set_pckt_gen_init(classEFC_SET_GENERATOR_MAIN *);
extern "C" unsigned int calc_efc_set_connect_mat(classEFFECT *, unsigned char, unsigned char, void *);
extern "C" EFC_PCKT_GEN_POLYGON * call(classEFC_PCKT_SYS *);
extern "C" void efc_set_kfrm_mass_polygon_init_event(classEFC_SET_GENERATOR_MAIN *, EFC_PCKT_GEN_POLYGON *, unsigned int);
extern "C" void efc_set_path_mass_polygon_init_event(classEFC_SET_GENERATOR_MAIN *, EFC_PCKT_GEN_POLYGON *, unsigned int);
extern "C" void efc_set_pckt_gen_polygon_init_event(classEFC_SET_GENERATOR_MAIN *, EFC_PCKT_GEN_POLYGON *);
extern "C" void efc_set_pckt_gen_polygon_calc_event(classEFC_SET_GENERATOR_MAIN *, EFC_PCKT_GEN_POLYGON *, unsigned int);
extern "C" unsigned int move(classEFC_PCKT_SYS *, void *);
extern "C" void efc_set_kfrm_mass_polygon_move(void);
extern "C" void efc_set_path_mass_polygon_move(void);
extern "C" void efc_con_set_path_mass_polygon_move(void);
extern "C" void efc_con_set_pckt_gen_polygon_move(void);
extern "C" void efc_set_pckt_gen_polygon_move(void);

extern unsigned int DAT_004ec274;
#define RAND_STEP() (DAT_004ec274 = \
    ((DAT_004ec274 << 1) + (DAT_004ec274 >> 31) + 1) ^ 0x873ca9e5u)

inline unsigned short spread_calc(unsigned short a, unsigned short r)
{
    if (!(a & 0xf000)) {
        return a & 0xfff;
    } else {
        return (a & 0xfff) + (r & (0xfff >> (12 - (a >> 12))));
    }
}

inline int flag_ck(unsigned char flag, unsigned char mask)
{
    if (flag & mask) {
        return 1;
    }
    return 0;
}

inline int disp_check(unsigned char mode, unsigned char mask)
{
    if (mode) {
        if (DAT_004ea16c & 0x40000000) {
            if (mode & 2) {
                return 0;
            }
        } else {
            if (mode & 1) {
                return 0;
            }
        }
    }
    if (mask) {
        if (!(unsigned char)~(mask | DAT_004e74a5)) {
            return 0;
        }
    }
    return 1;
}

#define MAIN ((classEFC_SET_GENERATOR_MAIN *)this)

unsigned int classEFC_CON_SET_GENERATOR_MAIN::efc_con_set_pckt_gen_move_event(void)
{
    unsigned int result = 0;
    classEFC_PCKT_SYS * pSys;
    EFC_PCKT_GEN_POLYGON * pPckt;
    int num;
    unsigned int mat_flag;

    if (mpConnect) {
        if (!calc_efc_con_set_pos((classEFFECT *)this, mConnect0, mConnect1, mPos)) {
            mStatus |= 0x8000;
            return 0;
        }
        if (mpConnect) {
            mConnect_dir = calc_efc_set_connect_dir((classEFFECT *)this, mConnect1);
        } else {
            mMode = 3;
        }
    }
    if (mRno0 == 0) {
        if (!efc_set_pckt_gen_init(MAIN)) {
            mStatus |= 0x8000;
            return 0;
        }
        mRno0 = 1;
    }
    pSys = mpSys;
    if (disp_check(mpData->disp_mode, mpData->disp_mask)) {
        mStatus |= 1;
    } else {
        mStatus &= 0xfffe;
    }
    if (flag_ck(mCol_flag, 0x40) && flag_ck(mCol_flag, 0x80)) {
        if (--mCol_wait <= 0) {
            unsigned int no = mCol_no + mCol_add;
            unsigned int max = 0xff >> ((mCol_flag & 0x30) >> 4);
            if (max < no) {
                if (mCol_flag & 0x80) {
                    no = no - max - 1;
                } else {
                    no = max;
                    mCol_flag &= 0xbf;
                }
            }
            mCol_no = no;
            mCol_wait = mCol_flag & 0xf;
        }
        mColor = (mColor & 0xff000000) | (mpCol_tbl[mCol_no] & 0xffffff);
    }
    if (mpConnect) {
        mat_flag = calc_efc_set_connect_mat((classEFFECT *)this, mConnect0, mConnect1, (void *)0x70000240);
    } else {
        mat_flag = 0;
    }
    switch (mMode) {
    case 0:
        if ((mTimer = spread_calc(mpData->rest, RAND_STEP())) == 0) {
            mTimer = spread_calc(mpData->wait, RAND_STEP() >> 3);
            mInterval = spread_calc(mpData->interval, RAND_STEP() >> 6);
            mMode = 1;
        } else {
            mMode = 2;
        }
        break;
    case 1:
        if (mInterval == 0) {
            num = spread_calc(mpData->num, RAND_STEP());
            if (!num) {
                num = 1;
            }
            switch (mType & 0xf) {
            case 9:
                do {
                    if ((pPckt = call(pSys))) {
                        efc_set_kfrm_mass_polygon_init_event(MAIN, pPckt, mat_flag);
                    }
                } while (--num);
                break;
            case 10:
                do {
                    if ((pPckt = call(pSys))) {
                        efc_set_path_mass_polygon_init_event(MAIN, pPckt, mat_flag);
                    }
                } while (--num);
                break;
            default:
                if (((mConnect1 >> 2) & 3) == 1) {
                    do {
                        if ((pPckt = call(pSys))) {
                            efc_set_pckt_gen_polygon_init_event(MAIN, pPckt);
                            pPckt->mFlag &= 0xf3;
                        }
                    } while (--num);
                } else {
                    do {
                        if ((pPckt = call(pSys))) {
                            efc_set_pckt_gen_polygon_init_event(MAIN, pPckt);
                            efc_set_pckt_gen_polygon_calc_event(MAIN, pPckt, mat_flag);
                        }
                    } while (--num);
                }
                break;
            }
            result = 1;
            mInterval = spread_calc(mpData->interval, RAND_STEP() >> 3);
        } else {
            mInterval--;
        }
        if (mpData->count) {
            if (++mCount == mpData->count) {
                mMode = 3;
                break;
            }
        }
        if (--mTimer <= 0) {
            if ((mTimer = spread_calc(mpData->rest, RAND_STEP())) == 0) {
                mTimer = spread_calc(mpData->wait, RAND_STEP() >> 3);
                mInterval = spread_calc(mpData->interval, RAND_STEP() >> 6);
                mMode = 1;
            } else {
                mMode = 2;
            }
        }
        break;
    case 2:
        if (--mTimer <= 0) {
            mTimer = spread_calc(mpData->wait, RAND_STEP() >> 3);
            mInterval = spread_calc(mpData->interval, RAND_STEP() >> 6);
            mMode = 1;
        }
        break;
    case 3:
        if (mAlive == 0) {
            mStatus |= 0x8000;
            return 0;
        }
        break;
    }
    *(classEFC_CON_SET_GENERATOR_MAIN **)0x700002e0 = this;
    *(unsigned int *)0x700002e4 = mat_flag;
    switch (mType & 0xf) {
    case 9:
        mAlive = move(pSys, (void *)efc_set_kfrm_mass_polygon_move);
        break;
    case 10:
        if (((mConnect1 >> 2) & 3) == 0) {
            mAlive = move(pSys, (void *)efc_set_path_mass_polygon_move);
        } else {
            mAlive = move(pSys, (void *)efc_con_set_path_mass_polygon_move);
        }
        break;
    default:
        if (((mConnect1 >> 2) & 3) == 1) {
            mAlive = move(pSys, (void *)efc_con_set_pckt_gen_polygon_move);
        } else {
            mAlive = move(pSys, (void *)efc_set_pckt_gen_polygon_move);
        }
        break;
    }
    return result;
}

#endif
