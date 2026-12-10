#ifndef RECOVERED_C_EMNPC_CORE_EM_COM_ATTACK_CTRL_CPP
#define RECOVERED_C_EMNPC_CORE_EM_COM_ATTACK_CTRL_CPP

// Recovered from c_emnpc_core.cpp: em_com_attack_ctrl at 0x2484f0, 180
// bytes.  Reads mpTarget (+0x514) before calling com_attack_move (0x1b9f00),
// sets the +0x4f5 flag, checks bit 0 of +0x710 (when clear it keeps the
// spline seq_get(0) bit 0x800000 in an unsigned long temp), and on success
// computes Dir_get from the +0x90/+0x98 positions of this and the target and
// calls Dir_move on +0xb2 with 0x80.  The int rep; declaration must precede
// pObj so rep lands in s1 and pObj in s0; a single goto done/return shares
// the epilogue.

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
    char pad5[0x514 - 0x4f6];
    classOBJ_MODEL *mpTarget;
    char pad6[0x710 - 0x518];
    unsigned int m710;

    int em_com_attack_ctrl();
};

extern "C" int com_attack_move(void *);
extern "C" short Dir_get(float Pos_x, float Pos_z, float Tgt_x,
                         float Tgt_z);
extern "C" int Dir_move(short *pDir, short tgt_dir, short add_dir);

int classEMNPC_CORE::em_com_attack_ctrl()
{
    int rep;
    classOBJ_MODEL *pObj = mpTarget;
    unsigned long v;
    int tdir;

    rep = com_attack_move(this);
    m4f5 = 1;
    if ((m710 & 1) != 0)
        v = 0;
    else
        v = mpMotion_spline->seq_get(0) & 0x800000UL;
    if (v != 0)
        goto done;
    if (pObj == 0)
        goto done;
    tdir = Dir_get(m90, m98, pObj->m90, pObj->m98);
    Dir_move(&mB2, tdir, 0x80);
done:
    return rep;
}

#endif
