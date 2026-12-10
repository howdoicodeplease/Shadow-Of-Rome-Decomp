// Recovered from em23.cpp: em23_special_fire_barrel at 0x3d57d0, 420 bytes.
// Special fire barrel: state 0 advances, sets m8, m4cd=-1, com_wep(4,189), m4=180 and frame 5322/0; state 1 on motion end advances, clears m2d/m2e, sets m26=1, com_wep(4,189) and frame 2560/0; state 2 decrements m4 or, when zero, scans the 0x4e69f0 list for data+2==44 and on none sets m26=0, m9=39 and m738=1793; tail ORs 7 into the signed m730.

#ifndef RECOVERED_EM23_SPECIAL_FIRE_BARREL_CPP
#define RECOVERED_EM23_SPECIAL_FIRE_BARREL_CPP

struct GAME_STATE {
    char pad0[4];
    short m4;
    char pad1[0x8 - 0x6];
    unsigned char m8;
    unsigned char m9;
    char pad2[0x26 - 0xa];
    unsigned char m26;
    char pad3[0x2d - 0x27];
    unsigned char m2d;
    unsigned char m2e;
};
struct LIST_NODE {
    LIST_NODE *next;
    char *data;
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
    char pad1[0x21c - 0x28];
    classMOTION_SPLINE *mpMotion;
    char pad2[0x4cd - 0x220];
    signed char m4cd;
    char pad3[0x730 - 0x4ce];
    signed char m730;
    char pad4[0x738 - 0x731];
    union {
        int m738;
        struct {
            char pad[3];
            unsigned char m73b;
        } b;
    } u;
};
extern GAME_STATE *DAT_004b1fe4 __attribute__((section(".sdata")));
extern LIST_NODE *DAT_004e69f0 __attribute__((section(".data")));
extern "C" void com_wep_ex_motion_set(void *, int, int);

void em23_special_fire_barrel(classEMNPC_CORE *pEm)
{
    switch (pEm->u.b.m73b) {
    case 0:
        pEm->u.b.m73b++;
        DAT_004b1fe4->m8 = 1;
        pEm->m4cd = -1;
        DAT_004b1fe4->m4 = 180;
        com_wep_ex_motion_set(pEm, 4, 189);
        pEm->mpMotion->frame_add_set(5322, 0);
        break;
    case 1:
        if (pEm->mpMotion->v1(0) != 0) {
            pEm->u.b.m73b++;
            DAT_004b1fe4->m2d = 0;
            DAT_004b1fe4->m2e = 0;
            DAT_004b1fe4->m26 = 1;
            com_wep_ex_motion_set(pEm, 4, 189);
            pEm->mpMotion->frame_add_set(2560, 0);
        }
        break;
    case 2:
        if (DAT_004b1fe4->m4 != 0)
            DAT_004b1fe4->m4--;
        else {
            LIST_NODE *n = DAT_004e69f0;
            unsigned short count = 0;
            while (n != 0) {
                if (*(unsigned char *)(n->data + 2) == 44)
                    count++;
                n = n->next;
            }
            if (count == 0) {
                DAT_004b1fe4->m26 = 0;
                DAT_004b1fe4->m9 = 39;
                pEm->u.m738 = 1793;
            }
        }
        break;
    }
    pEm->m730 |= 7;
}

#endif
