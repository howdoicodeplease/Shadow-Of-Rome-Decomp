// Recovered from em23.cpp: em23_special_berserk at 0x3d55a0, 552 bytes.
// Special berserk: state 0 sets m8, m24=1 and m22=1800, advances, com_wep(4,176), frame 2788/64, creates a SCREFC effect (id 22) into m28; when present clears record+3, clears its 10-byte array at +0x34 except index 4, stores 0x00202064 at +0x48 and 150 at +0x4d. State 1 spawns se_call_setid_com 0x32230900 at frame 114 and 0x31230900 at frame 298, sets record+3=1 at frame 300, and clears m8 on motion end.

#ifndef RECOVERED_EM23_SPECIAL_BERSERK_CPP
#define RECOVERED_EM23_SPECIAL_BERSERK_CPP

struct SCREFC_HDR {
    char pad0[3];
    unsigned char m3;
    char pad1[0x34 - 4];
    unsigned char m34[10];
    char pad2[0x48 - 0x3e];
    int m48;
    char pad3[0x4d - 0x4c];
    unsigned char m4d;
};
struct GAME_STATE {
    char pad0[8];
    unsigned char m8;
    char pad1[0x10 - 0x9];
    float m10;
    short m14;
    short m16;
    char pad2[0x22 - 0x18];
    short m22;
    unsigned char m24;
    char pad3[0x28 - 0x25];
    SCREFC_HDR *m28;
};
class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};
class classEMNPC_CORE {
public:
    unsigned char m0;
    unsigned char m1;
    unsigned char m2;
    char pad0[0x20 - 3];
    unsigned long long m20;
    char pad1[0xb2 - 0x28];
    short mB2;
    char pad2[0xe0 - 0xb4];
    unsigned int mE0;
    char pad3[0x21c - 0xe4];
    classMOTION_SPLINE *mpMotion;
    char pad4[0x73b - 0x220];
    unsigned char m73b;
};
extern GAME_STATE *DAT_004b1fe4 __attribute__((section(".sdata")));
extern char DAT_00547280[] __attribute__((section(".data")));
extern char DAT_004e69e0 __attribute__((section(".data")));
extern "C" void *get_pl_work_adr(void *, int, void *);
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" SCREFC_HDR *create(void *, int, unsigned char);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void se_call_setid_com__FUiUiUcUcPfUiScUc(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);

void em23_special_berserk(classEMNPC_CORE *pEm)
{
    unsigned char *p = (unsigned char *)pEm;
    get_pl_work_adr(&DAT_004e69e0, 0, 0);
    switch (pEm->m73b) {
    case 0:
        DAT_004b1fe4->m8 = 1;
        DAT_004b1fe4->m24 = 1;
        DAT_004b1fe4->m22 = 1800;
        pEm->m73b++;
        com_wep_ex_motion_set(pEm, 4, 176);
        pEm->mpMotion->frame_add_set(2788, 64);
        DAT_004b1fe4->m28 = create(&DAT_00547280, 22, 1);
        if (DAT_004b1fe4->m28 == 0)
            break;
        DAT_004b1fe4->m28->m3 = 0;
        for (int i = 0; i < 10; i++) {
            if (i != 4)
                DAT_004b1fe4->m28->m34[i] = 0;
        }
        DAT_004b1fe4->m28->m48 = 0x00202064;
        DAT_004b1fe4->m28->m4d = 150;
        break;
    case 1:
        if (frame_no_get(pEm->mpMotion, 0) == 114)
            se_call_setid_com__FUiUiUcUcPfUiScUc(0x32230900, (unsigned int)pEm,
                p[1], p[2], (float *)(*(unsigned int *)(p + 0xe0) + 0x2b0), 0, 0, 0);
        if (frame_no_get(pEm->mpMotion, 0) == 298)
            se_call_setid_com__FUiUiUcUcPfUiScUc(0x31230900, (unsigned int)pEm,
                p[1], p[2], (float *)(*(unsigned int *)(p + 0xe0) + 0x2b0), 0, 0, 0);
        if (frame_no_get(pEm->mpMotion, 0) == 300) {
            if (DAT_004b1fe4->m28 != 0 && DAT_004b1fe4->m28->m3 == 0)
                DAT_004b1fe4->m28->m3 = 1;
        }
        if (pEm->mpMotion->v1(0) != 0)
            DAT_004b1fe4->m8 = 0;
        break;
    }
}

#endif
