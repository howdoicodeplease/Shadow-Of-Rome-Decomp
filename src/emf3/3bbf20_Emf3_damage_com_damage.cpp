#ifndef RECOVERED_EMF3_COM_DAMAGE_CPP
#define RECOVERED_EMF3_COM_DAMAGE_CPP

// Recovered from emf3.cpp: Emf3_damage_com_damage at 0x3bbf20, 120 bytes.
// State 0 first asks com_damage_move(pEm); when it returns non-zero it calls
// frame_add_set(mpMotion_spline, 0, 0), clears the two bytes at +0x4cd and
// +0x4c9, and calls damage_quit(pEm, 0).  Both byte clears must be written
// before damage_quit: retail schedules +0x4c9 into the jal delay slot, with
// +0x4cd just before the argument setup.  State 1 does nothing; cases listed
// 0,1 give the 1/0 dispatch.

extern "C" int com_damage_move__14classCHARACTERFv(void *);
extern "C" void frame_add_set__18classMOTION_SPLINEFiUi(void *, int, unsigned int);
extern "C" void damage_quit__15classEMNPC_COREFi(void *, int);

class classEMNPC_EX {
public:
    unsigned char pad0[0x17];
    unsigned char m17;
    unsigned char pad1[0x21c - 0x18];
    void *mpMotion_spline;
    unsigned char pad2[0x4c9 - 0x220];
    unsigned char m4c9;
    unsigned char pad3[0x4cd - 0x4ca];
    unsigned char m4cd;
};

void Emf3_damage_com_damage(classEMNPC_EX *pEm)
{
    switch (pEm->m17) {
    case 0:
        if (com_damage_move__14classCHARACTERFv(pEm) != 0) {
            frame_add_set__18classMOTION_SPLINEFiUi(pEm->mpMotion_spline, 0, 0);
            pEm->m4cd = 0;
            pEm->m4c9 = 0;
            damage_quit__15classEMNPC_COREFi(pEm, 0);
        }
        break;
    case 1:
        break;
    }
}

#endif
