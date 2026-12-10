// Recovered from emf2.cpp: emf2_attack_step_fb_triple at 0x380a50, 704 bytes.
// step back, step in, triple attack

// Recovered from emf2.cpp: emf2_attack_step_fb_triple at 0x380a50, 704 bytes.
// Step back, step in, then a triple attack: state 1 steps back 7 units a
// frame (motion 2566) and state 2 steps forward (motion 2565), both facing
// the target.  State 3 plays motion 2613 with a four-step attack parameter
// table, stepping it on each hit bit.  The table is a stack copy of .data
// 0x473a90.

#ifndef RECOVERED_EMF2_ATTACK_STEP_FB_TRIPLE_CPP
#define RECOVERED_EMF2_ATTACK_STEP_FB_TRIPLE_CPP

struct GAME_STATE {
    char pad0[8];
    unsigned char m8;
    char pad1[0xe - 9];
    unsigned short mE;
    char pad2[0x14 - 0x10];
    short m14;
    char pad3[0x18 - 0x16];
    struct EMF2_ATK_PARAM_TBL *m18;
};

struct EMF2_ATK_PARAM_TBL {
    int mGroup;
    int mId;
};
class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_set(int frame, int blend);
};
class classEMNPC_CORE {
public:
    char pad0[0x20];
    unsigned long long m20;
    char pad1[0xb2 - 0x28];
    short mB2;
    char pad2[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;
    char pad3[0x71d - 0x220];
    unsigned char m71d;
    char pad4[0x73b - 0x71e];
    unsigned char m73b;
};
extern GAME_STATE *DAT_004b1ee8 __attribute__((section(".sdata")));
extern char DAT_004e69e0 __attribute__((section(".data")));
extern "C" void *get_pl_work_adr(void *, int, void *);
extern "C" void func_1b9b10(classEMNPC_CORE *, int, int);
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" int func_23e470(classMOTION_SPLINE *, int);
extern "C" void Dir_move(short *, short, short);
extern "C" void func_1b9920(classEMNPC_CORE *);
class classOBJ_MODEL;
void Pos_set(classOBJ_MODEL *pObj, float x, float y, float z);

void emf2_attack_step_fb_triple(classEMNPC_CORE *pEm)
{
    get_pl_work_adr(&DAT_004e69e0, 0, 0);
    {
        EMF2_ATK_PARAM_TBL atk_step_fb_triple_param_tbl[4] = { { 1, 19 }, { 1, 20 }, { 2, 19 }, { 1, 21 } };

        switch (pEm->m73b) {
        case 0:
            pEm->m73b++;
            pEm->m71d = 0;
            DAT_004b1ee8->m8 = 1;
            com_wep_ex_motion_set(pEm, 0, 0);
            pEm->mpMotion->frame_set(2566, 64);
        case 1:
            Dir_move(&pEm->mB2, DAT_004b1ee8->m14, 64);
            Pos_set((classOBJ_MODEL *)pEm, 0.0f, 0.0f, -7.0f);
            if (pEm->mpMotion->v1(0) != 0) {
                pEm->m73b++;
                com_wep_ex_motion_set(pEm, 0, 0);
                pEm->mpMotion->frame_set(2565, 64);
            }
            break;
        case 2:
            Dir_move(&pEm->mB2, DAT_004b1ee8->m14, 64);
            Pos_set((classOBJ_MODEL *)pEm, 0.0f, 0.0f, 7.0f);
            if (pEm->mpMotion->v1(0) != 0) {
                pEm->m73b++;
                DAT_004b1ee8->m18 = atk_step_fb_triple_param_tbl;
                func_1b9b10(pEm, DAT_004b1ee8->m18->mGroup, DAT_004b1ee8->m18->mId);
                com_wep_ex_motion_set(pEm, 1, 0);
                pEm->mpMotion->frame_set(2613, 64);
                *(unsigned long long *)((char *)pEm + 0x20) |= 0x80000000ULL;
            }
            break;
        case 3:
            if ((func_23e470(pEm->mpMotion, 0) & 0x800000) != 0)
                Dir_move(&pEm->mB2, DAT_004b1ee8->m14, 64);
            if ((func_23e470(pEm->mpMotion, 0) & 0x40000) != 0) {
                DAT_004b1ee8->m18++;
                func_1b9b10(pEm, DAT_004b1ee8->m18->mGroup, DAT_004b1ee8->m18->mId);
            }
            func_1b9920(pEm);
            if (pEm->mpMotion->v1(0) != 0)
                DAT_004b1ee8->m8 = 0;
            *(unsigned long long *)((char *)pEm + 0x20) |= 0x40000000ULL;
            break;
        }
    }
}

#endif
