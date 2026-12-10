// Recovered from com_damage.cpp: Com_damage_crash at 0x1ca100, 352 bytes.
// Sibling of Com_damage_female_gladiator_crash (0x1bfbc0): a3=54 in the func_1b94d0 tail call and no m665 flip.

#ifndef RECOVERED_COM_DAMAGE_CRASH_CPP
#define RECOVERED_COM_DAMAGE_CRASH_CPP

// Recovered from com_damage.cpp: Com_damage_crash at 0x1bfbc0, 360 bytes.
// Three-state damage handler: state 0 sets the +0x30 bit, chooses frame 397/389 with blend 2112 from m665, calls func_1bbf10 and optionally func_22ba60, then breaks; state 1 calls func_1b3fe0(m46f) and falls into state 2; state 2 waits on the second motion virtual, then calls func_23e230 and func_1b94d0(pCom,2,4,-1), flips m665 and clears m4cd. The tail ORs 8 into +0x30 and returns 0.

#ifndef RECOVERED_COM_DAMAGE_FEMALE_GLADIATOR_CRASH_CPP
#define RECOVERED_COM_DAMAGE_FEMALE_GLADIATOR_CRASH_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};

class classCHARACTER {
public:
    char pad0[0x30];
    unsigned long long m30;
    char pad1[0x21c - 0x38];
    classMOTION_SPLINE *mpMotion;
    char pad2[0x460 - 0x220];
    unsigned long long m460;
    char pad3[0x46f - 0x468];
    unsigned char m46f;
    char pad4[0x4cd - 0x470];
    unsigned char m4cd;
    char pad5[0x665 - 0x4ce];
    signed char m665;
    char pad6[0x668 - 0x666];
    signed char m668;
};

extern "C" void func_1bbf10(classCHARACTER *, int, int);
extern "C" void func_22ba60(void *, classCHARACTER *, void *, int, int, int);
extern "C" void func_1b3fe0(classCHARACTER *, int, int, int);
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);
extern "C" void func_1b94d0(classCHARACTER *, int, int, int);

int Com_damage_crash(classCHARACTER *pCom)
{
    switch (pCom->m668) {
    case 0:
        pCom->m30 |= 1;
        if (pCom->m665 == 0)
            pCom->mpMotion->frame_add_set(397, 2112);
        else
            pCom->mpMotion->frame_add_set(389, 2112);
        func_1bbf10(pCom, 0x900090d, 0);
        if ((pCom->m460 & 1) != 0)
            func_22ba60((void *)0x4530b00, pCom, (void *)((char *)pCom + 0x90),
                        0, 0, 0);
        pCom->m668++;
        break;
    case 1:
        func_1b3fe0(pCom, pCom->m46f, 0, 0);
        pCom->m668++;
    case 2:
        if (pCom->mpMotion->v1(0) != 0) {
            func_23e230(pCom->mpMotion, 0, 0);
            func_1b94d0(pCom, 2, 4, 54);
            pCom->m4cd = 0;
        }
        break;
    }
    pCom->m30 |= 8;
    return 0;
}

#endif

#endif
