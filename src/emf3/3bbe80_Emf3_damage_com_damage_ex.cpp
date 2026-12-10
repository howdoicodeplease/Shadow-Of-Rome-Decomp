#ifndef RECOVERED_EMF3_EMF3_DAMAGE_COM_DAMAGE_EX_CPP
#define RECOVERED_EMF3_EMF3_DAMAGE_COM_DAMAGE_EX_CPP

// Recovered from emf3.cpp: Emf3_damage_com_damage_ex at 0x3bbe80, 152 bytes.
// State 0 calls the single-entry damage table at the free-record selector and,
// when it reports a hit, calls frame_add_set(0,0), clears m4cd and m4c9, and
// runs damage_quit(0).  State 1 and the default do nothing.
//
// The local table initializer needs a gp-relative constant pool: build with
// -sdatathreshold=8, gp 0x4b8a70 and a pinned .sdata at 0x4b1878 so the
// lwc1/swc1 copy reads -29176(gp) like retail.  Both field clears must precede
// damage_quit; the scheduler then fills the jal delay with the m4c9 store.

class classCHARACTER;

int emf3_damage_panic(classCHARACTER *pCom);

struct EMF3_FREE {
    char pad0[0x18];
    unsigned char m18;
};

class classMOTION_SPLINE {
public:
    void frame_add_set(int add, unsigned int work_attr);
};

class classEMNPC_CORE {
public:
    void damage_quit(int flag);
};

class classEMNPC_EX {
public:
    char pad0[0x17];
    unsigned char mRno3;
    char pad1[0x21c - 0x18];
    classMOTION_SPLINE *mpMotion;
    char pad2[0x4c9 - 0x220];
    unsigned char m4c9;
    char pad3[0x4cd - 0x4ca];
    signed char m4cd;
    char pad4[0x9a0 - 0x4ce];
    EMF3_FREE mEmnpc_free;
};

typedef int (*EMF3_DAMAGE_FUNC)(classCHARACTER *);

void Emf3_damage_com_damage_ex(classEMNPC_EX *pEm)
{
    EMF3_DAMAGE_FUNC emf3_damage_tbl[1] = { emf3_damage_panic };
    EMF3_FREE *pFree = &pEm->mEmnpc_free;

    switch (pEm->mRno3) {
    case 0:
        if (emf3_damage_tbl[pFree->m18]((classCHARACTER *)pEm) != 0) {
            pEm->mpMotion->frame_add_set(0, 0);
            pEm->m4cd = 0;
            pEm->m4c9 = 0;
            ((classEMNPC_CORE *)pEm)->damage_quit(0);
        }
        break;
    case 1:
        break;
    default:
        break;
    }
}

#endif
