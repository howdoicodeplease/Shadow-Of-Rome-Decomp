#ifndef RECOVERED_C_EMNPC_CORE_EM_COM_ATTACK_HORMING_CPP
#define RECOVERED_C_EMNPC_CORE_EM_COM_ATTACK_HORMING_CPP

// Recovered from c_emnpc_core.cpp: em_com_attack_horming at 0x248440, 176
// bytes.  Sets the +0x4f5 flag; when bit 0 of +0x710 is clear it reads the
// spline seq_get(0) and keeps bit 0x800000 (the temporary must be unsigned
// long for the dsll32/dsrl32 zero-extension).  A set bit, a null pObj, or the
// flag return early; otherwise it computes the heading with Dir_get (0x132190)
// from the +0x90/+0x98 positions and calls Dir_move (0x131f20) on +0xb2.

class classMOTION_SPLINE {
public:
    unsigned int seq_get(unsigned int work_attr);
};

class classOBJ_MODEL {
public:
    char pad0[0x90];
    float m90;
    char pad1[0x98 - 0x94];
    float m98;
};

class classEMNPC_CORE {
public:
    char pad0[0x90];
    float m90;
    char pad1[0x98 - 0x94];
    float m98;
    char pad2[0xb2 - 0x9c];
    short mB2;
    char pad3[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion_spline;
    char pad4[0x4f5 - 0x220];
    unsigned char m4f5;
    char pad5[0x710 - 0x4f6];
    unsigned int m710;

    void em_com_attack_horming(classOBJ_MODEL *pObj, int rot);
};

extern "C" short Dir_get(float Pos_x, float Pos_z, float Tgt_x,
                         float Tgt_z);
extern "C" int Dir_move(short *pDir, short tgt_dir, short add_dir);

void classEMNPC_CORE::em_com_attack_horming(classOBJ_MODEL *pObj, int rot)
{
    unsigned long v;
    int tdir;

    m4f5 = 1;
    if ((m710 & 1) != 0)
        v = 0;
    else
        v = mpMotion_spline->seq_get(0) & 0x800000UL;
    if (v != 0)
        return;
    if (pObj == 0)
        return;
    tdir = Dir_get(m90, m98, pObj->m90, pObj->m98);
    Dir_move(&mB2, tdir, rot);
}

#endif
