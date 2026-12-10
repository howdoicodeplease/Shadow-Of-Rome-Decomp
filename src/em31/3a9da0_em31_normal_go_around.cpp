// Recovered from em31.cpp: em31_normal_go_around at 0x3a9da0, 568 bytes.
// Normal go around: state 0 advances, sets m8/mE, stores emr_near_node_get into m28; the line check failure sets m9=36/m738=1025 and returns; when Vu0_distance < 100 it advances to the next (mF==0) or previous node; com_wep(0,0) and frame 2562/64. State 1 recomputes m14 from Dir_get against node+0x20/+0x28, Dir_move blend 64, then mC==7 returns after clearing m8, distance < 100 clears m8, func_3a42c0 success sets m9=60/m738=3074 and returns, else em31_around_attack_check.

#ifndef RECOVERED_EM31_NORMAL_GO_AROUND_CPP
#define RECOVERED_EM31_NORMAL_GO_AROUND_CPP

struct GAME_STATE {
    char pad0[8];
    unsigned char m8;
    unsigned char m9;
    char pad1[0xc - 0xa];
    unsigned char mC;
    char pad2[0xe - 0xd];
    unsigned char mE;
    unsigned char mF;
    char pad3[0x14 - 0x10];
    short m14;
    char pad4[0x28 - 0x16];
    void *m28;
};
struct NODE {
    char pad0[0x20];
    float m20;
    char padmid[0x28 - 0x24];
    float m28;
};
class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};
class classEMNPC_CORE {
public:
    char pad0[0x20];
    unsigned long long m20;
    char pad1[0x90 - 0x28];
    float m90;
    char padmid[0x98 - 0x94];
    float m98;
    char pad2[0xb2 - 0x9c];
    short mB2;
    char pad3[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;
    char pad4[0x738 - 0x220];
    union {
        int m738;
        struct {
            char pad[3];
            unsigned char m73b;
        } b;
    } u;
};
extern GAME_STATE *DAT_004b1f4c __attribute__((section(".sdata")));
extern char DAT_00556a10[] __attribute__((section(".data")));
extern char DAT_004c8a60[] __attribute__((section(".data")));
extern char DAT_004e69e0 __attribute__((section(".data")));
extern "C" void *get_pl_work_adr(void *, int, void *);
extern "C" NODE *emr_near_node_get(void *, float *, int);
extern "C" int Adj_scr_line_check(void *, unsigned int, float *, float *, void *, void *);
extern "C" float Vu0_distance(float *, float *);
extern "C" NODE *emr_next_node_get(void *, void *);
extern "C" NODE *emr_prev_node_get(void *, void *, int);
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" short Dir_get(float Pos_x, float Pos_z, float Tgt_x, float Tgt_z);
extern "C" int Dir_move(short *pDir, short tgt_dir, short add_dir);
extern "C" int func_3a42c0(classEMNPC_CORE *);
extern "C" void em31_around_attack_check(classEMNPC_CORE *);

void em31_normal_go_around(classEMNPC_CORE *pEm)
{
    get_pl_work_adr(&DAT_004e69e0, 0, 0);
    switch (pEm->u.b.m73b) {
    case 0: {
        pEm->u.b.m73b++;
        DAT_004b1f4c->m8 = 1;
        DAT_004b1f4c->mE = 1;
        DAT_004b1f4c->m28 = emr_near_node_get(&DAT_00556a10, &pEm->m90, 0);
        if (Adj_scr_line_check(&DAT_004c8a60, 1,
                &((NODE *)DAT_004b1f4c->m28)->m20, &pEm->m90, 0, 0) & 1) {
            DAT_004b1f4c->m9 = 36;
            pEm->u.m738 = 1025;
            return;
        }
        if (Vu0_distance(&pEm->m90, &((NODE *)DAT_004b1f4c->m28)->m20) < 100.0f) {
            if (DAT_004b1f4c->mF == 0)
                DAT_004b1f4c->m28 = emr_next_node_get(&DAT_00556a10, DAT_004b1f4c->m28);
            else
                DAT_004b1f4c->m28 = emr_prev_node_get(&DAT_00556a10, DAT_004b1f4c->m28, 0);
        }
        com_wep_ex_motion_set(pEm, 0, 0);
        pEm->mpMotion->frame_add_set(2562, 64);
        break;
    }
    case 1: {
        NODE *n = (NODE *)DAT_004b1f4c->m28;
        DAT_004b1f4c->m14 = Dir_get(pEm->m90, pEm->m98, n->m20, n->m28);
        Dir_move(&pEm->mB2, DAT_004b1f4c->m14, 64);
        float d = Vu0_distance(&pEm->m90, &((NODE *)DAT_004b1f4c->m28)->m20);
        if (DAT_004b1f4c->mC == 7) {
            DAT_004b1f4c->m8 = 0;
            return;
        }
        if (d < 100.0f)
            DAT_004b1f4c->m8 = 0;
        if (func_3a42c0(pEm) != 0) {
            DAT_004b1f4c->m9 = 60;
            pEm->u.m738 = 3074;
            return;
        }
        em31_around_attack_check(pEm);
        break;
    }
    }
}

#endif
