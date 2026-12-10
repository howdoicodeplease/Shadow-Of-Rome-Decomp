// Recovered from area071.cpp: area071_mess_check at 0x3322d0, 1308 bytes.
// fable2 clean C

// Recovered from area071.cpp: area071_mess_check at 0x3322d0, 1308 bytes.
// Tutorial messages of the arena: each message id has a condition (weapon
// thrown, weapon nearly broken, salvo gauge full and so on); when it is met
// the message is queued and its flag set so that it shows once.

#ifndef RECOVERED_AREA071_MESS_CHECK_CPP
#define RECOVERED_AREA071_MESS_CHECK_CPP

class classMESSAGE;
class classWORK_MAN;
class classWEAPON_MAN;

class classWEAPON {
public:
    unsigned char _pad_0[2];
    unsigned char mId;             // +0x2
    unsigned char _pad_3[0x380 - 3];
    short mLife_max;               // +0x380
    short mLife;                   // +0x382
    unsigned char _pad_384[0x4e8 - 0x384];
    unsigned long mAttr;           // +0x4e8
};

class classPLAYER {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;      // +0x20
    unsigned char _pad_28[0x51c - 0x28];
    classWEAPON *mpWeapon[2];      // +0x51c
};

class classAREA {
public:
    unsigned char _pad_0[16];
    unsigned char m10;             // +0x10
    unsigned char m11;             // +0x11
    unsigned char m12;             // +0x12
    unsigned char m13;             // +0x13
    unsigned char _pad_14[4];
    unsigned short m18;            // +0x18
    unsigned short m1a;            // +0x1a
    unsigned short m1c;            // +0x1c
};

extern classWORK_MAN DAT_004e69e0;
extern classMESSAGE DAT_004f0830;
extern classWEAPON_MAN DAT_005558d0;
extern unsigned int DAT_00552548[];
extern unsigned int DAT_00552234;
extern int DAT_004ff5b8;
extern int DAT_004ff5bc;

extern "C" classPLAYER *get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" int set(classMESSAGE *, short, unsigned char, unsigned int);
extern "C" int wait_wep_num_get(classWEAPON_MAN *);

inline unsigned int flag_ck(unsigned int *tbl, unsigned int no)
{
    unsigned int *p = &tbl[no >> 5];
    return *p & (1 << (no & 31));
}

inline void flag_on(unsigned int *tbl, unsigned int no)
{
    tbl[no >> 5] |= 1 << (no & 31);
}

inline int salvo_gauge_full(void)
{
    return DAT_004ff5b8 >= DAT_004ff5bc;
}

#define LIFE_RATE(p) ((p)->mLife * 100 / (p)->mLife_max)

unsigned int area071_mess_check(classAREA *pArea, unsigned int flag_id)
{
    classPLAYER *pPl;
    unsigned int ret;
    classWEAPON *pWep;
    unsigned int step;

    ret = 1;
    pPl = get_pl_work_adr(&DAT_004e69e0, 0, 0);
    if (!flag_ck(DAT_00552548, flag_id)) {
        ret = 0;
        switch (flag_id) {
        case 2:
            pWep = pPl->mpWeapon[1];
            if (pWep != 0 && (pWep->mAttr & 0x20000000)) {
                flag_on(DAT_00552548, flag_id);
                set(&DAT_004f0830, 54, 255, 0);
                ret = 1;
            }
            break;
        case 6:
            pWep = pPl->mpWeapon[1];
            if (pWep != 0) {
                if (pWep->mId == 37 || pWep->mId == 38 || pWep->mId == 39) {
                    flag_on(DAT_00552548, flag_id);
                    set(&DAT_004f0830, 62, 255, 0);
                    ret = 1;
                }
            }
            break;
        case 1:
            pWep = pPl->mpWeapon[0];
            if (pWep != 0 && LIFE_RATE(pWep) < 20) {
                flag_on(DAT_00552548, flag_id);
                set(&DAT_004f0830, 51, 255, 0);
                break;
            }
            pWep = pPl->mpWeapon[1];
            if (pWep != 0 && pWep->mId != 37 && pWep->mId != 38 && pWep->mId != 39 &&
                LIFE_RATE(pWep) < 20) {
                flag_on(DAT_00552548, flag_id);
                set(&DAT_004f0830, 51, 255, 0);
            }
            break;
        case 0:
            if (DAT_00552234 & 0x10000) {
                flag_on(DAT_00552548, flag_id);
            }
            break;
        case 4:
            if (pArea->m10 == 0) {
                if (pPl->mCondition & 0x400000) {
                    pArea->m10++;
                    pArea->m18 = 5;
                }
            } else if (--pArea->m18 == 0) {
                flag_on(DAT_00552548, 4);
                set(&DAT_004f0830, 60, 255, 0);
            }
            break;
        case 5:
            if (pArea->m11 == 0) {
                if (salvo_gauge_full()) {
                    pArea->m11++;
                    pArea->m1a = 10;
                }
            } else if (--pArea->m1a == 0) {
                set(&DAT_004f0830, 61, 255, 0);
                flag_on(DAT_00552548, 5);
            }
            break;
        case 3:
            step = pArea->m12;
            if (step == 0) {
                pWep = pPl->mpWeapon[0];
                if (pWep != 0 && (pWep->mAttr & 0x1000000)) {
                    pArea->m12 = 1;
                    pArea->m13 = 0;
                    pArea->m1c = 5;
                } else if (wait_wep_num_get(&DAT_005558d0) == 1) {
                    pArea->m12 = 2;
                    pArea->m13 = 0;
                    pArea->m1c = 5;
                }
            } else if ((unsigned char)step == 1) {
                if (pArea->m13 == 0) {
                    if (--pArea->m1c == 0) {
                        pArea->m13++;
                        set(&DAT_004f0830, 52, 255, 0);
                    }
                } else if (pPl->mpWeapon[0] == 0) {
                    set(&DAT_004f0830, 56, 255, 0);
                    flag_on(DAT_00552548, 3);
                }
            } else if ((unsigned char)step == 2) {
                if (pArea->m13 == 0) {
                    if (--pArea->m1c == 0) {
                        pArea->m13++;
                        set(&DAT_004f0830, 56, 255, 0);
                    }
                } else {
                    pWep = pPl->mpWeapon[0];
                    if (pWep != 0 && (pWep->mAttr & 0x1000000)) {
                        set(&DAT_004f0830, 52, 255, 0);
                        flag_on(DAT_00552548, 3);
                    }
                }
            }
            break;
        }
    }
    return ret;
}

#endif
