// Recovered from emf2.cpp: emf2_normal_turn at 0x382550, 1044 bytes.
// group3 clean C

#ifndef RECOVERED_EMF2_NORMAL_TURN_CPP
#define RECOVERED_EMF2_NORMAL_TURN_CPP

struct GAME_STATE {
    char pad0[8];
    unsigned char m8;
    unsigned char m9;
    char padA[0xc - 0xa];
    unsigned char mC;
    char padD[0x10 - 0xd];
    float m10;
    short m14;
    short m16;
};

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(int frame, int blend);
    void frame_add_set(int, unsigned int);
    unsigned char motion_no_get(unsigned int);
};

struct PL_WORK {
    char pad0[0x20];
    unsigned long mCondition;
    char pad28[0x620 - 0x28];
    signed char m620;
};

class classEMNPC_CORE {
public:
    char pad0[0x20];
    unsigned long mCondition;
    char pad28[0xb2 - 0x28];
    short mB2;
    char pad1[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;
    char pad2[0x738 - 0x220];
    unsigned char m738;
    unsigned char m739;
    unsigned char m73a;
    unsigned char m73b;
    char pad73c[0x750 - 0x73c];
    unsigned short m750;
    void motion_adj_neck_dir(int);
};

extern GAME_STATE *DAT_004b1ee8 __attribute__((section(".sdata")));
extern char DAT_004e69e0 __attribute__((section(".data")));
extern unsigned int DAT_004ec270;

#define RAND_STEP() \
    (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)
#define RNO_SET(p, v) (*(unsigned int *)&(p)->m738 = (v))

extern "C" PL_WORK *get_pl_work_adr(void *, int, void *);
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" int Dir_move(short *, short, short);
int emf2_avoid_check(classEMNPC_CORE *);

void emf2_normal_turn(classEMNPC_CORE *pEm)
{
    PL_WORK *pPl = get_pl_work_adr(&DAT_004e69e0, 0, 0);

    switch (pEm->m73b) {
    case 0: {
        int dir;
        int d;
        pEm->m73b++;
        DAT_004b1ee8->m8 = 1;
        dir = DAT_004b1ee8->m16 & 0xfff;
        d = 0x800 - dir;
        if (d < 0) d = -d;
        if ((short)d < 0x200) {
            pEm->m73b++;
            com_wep_ex_motion_set(pEm, 0, 0);
            pEm->mpMotion->set(0xa03, 64);
            pEm->mpMotion->frame_add_set(0x180, 0);
        }
        else if (dir < 0x600) {
            if (DAT_004b1ee8->m10 < 300.0f) {
                com_wep_ex_motion_set(pEm, 0, 0);
                pEm->mpMotion->set(0xa08, 64);
            }
            else if (pEm->mpMotion->motion_no_get(0) != 0x30) {
                com_wep_ex_motion_set(pEm, 1, 0);
                pEm->mpMotion->set(0xa30, 64);
            }
        }
        else if (dir > 0xa00) {
            if (DAT_004b1ee8->m10 < 300.0f) {
                com_wep_ex_motion_set(pEm, 0, 0);
                pEm->mpMotion->set(0xa07, 64);
            }
            else if (pEm->mpMotion->motion_no_get(0) != 0x30) {
                com_wep_ex_motion_set(pEm, 1, 0);
                pEm->mpMotion->set(0xa30, 64);
            }
        }
        break;
    }
    case 1:
        Dir_move(&pEm->mB2, DAT_004b1ee8->m14, 64);
    case 2:
        if (emf2_avoid_check(pEm)) {
            if (pPl->mCondition & 0x400000000UL) {
                if (DAT_004b1ee8->mC == 0) {
                    DAT_004b1ee8->m9 = 40;
                    RNO_SET(pEm, 0x1001);
                }
                else {
                    DAT_004b1ee8->m9 = 41;
                    RNO_SET(pEm, 0x1101);
                }
            }
            else if (DAT_004b1ee8->mC != 0 || pPl->m620 == 15) {
                switch (RAND_STEP() % 3) {
                case 0:
                    DAT_004b1ee8->m9 = 31;
                    RNO_SET(pEm, 0x10600);
                    break;
                case 1:
                    DAT_004b1ee8->m9 = 30;
                    RNO_SET(pEm, 0x20600);
                    break;
                case 2:
                    DAT_004b1ee8->m9 = 29;
                    RNO_SET(pEm, 0x30600);
                    break;
                }
            }
            else {
                DAT_004b1ee8->m9 = 52;
                RNO_SET(pEm, 0x402);
            }
            return;
        }
        if (pEm->mpMotion->end_check(0)) {
            if (pEm->mpMotion->motion_no_get(0) == 3) {
                pEm->m750 = 3;
                pEm->motion_adj_neck_dir(-1);
                pEm->mpMotion->set(0xa30, 64);
            }
            DAT_004b1ee8->m8 = 0;
        }
        break;
    }
    pEm->mCondition |= 1;
}

#endif
