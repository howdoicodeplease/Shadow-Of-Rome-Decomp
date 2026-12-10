// Recovered from com_damage.cpp: Com_damage_small_gladiator_guard at 0x1c12b0, 420 bytes.
// Small gladiator guard: splits m665 into direction (>>4) and variant (&0xf); state 0 ORs 1 into m30, calls com_wep(0 or 1,0) by direction, Com_damage_guard_efc_set(direction), frame 353/64 and sets m500 to -30 (variant nonzero) or -18, then advances; state 1 while m500 is nonzero runs Pos_set2(pCom+0x90, m4fe, 0,0,m500) and adds 0.75 clamping above zero, then Dir_move(m4fe,256) and sets the return when m1==2 with damage_cancel_check or on motion end; tail ORs 0x20000001 into m20.

#ifndef RECOVERED_COM_DAMAGE_SMALL_GLADIATOR_GUARD_CPP
#define RECOVERED_COM_DAMAGE_SMALL_GLADIATOR_GUARD_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};
class classCHARACTER {
public:
    unsigned char m0;
    unsigned char m1;
    char pad0[0x20 - 2];
    unsigned long long m20;
    char pad1[0x30 - 0x28];
    unsigned long long m30;
    char pad2[0x90 - 0x38];
    float m90;
    char pad3[0xb2 - 0x94];
    short mB2;
    char pad4[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;
    char pad5[0x4fe - 0x220];
    short m4fe;
    float m500;
    char pad6[0x665 - 0x504];
    signed char m665;
    char pad7[0x668 - 0x666];
    signed char m668;
};
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" void Com_damage_guard_efc_set(classCHARACTER *, int);
extern "C" void Pos_set2(float (*)[4], int, float, float, float);
extern "C" int Dir_move(short *pDir, short tgt_dir, short add_dir);
extern "C" int damage_cancel_check(classCHARACTER *);

int Com_damage_small_gladiator_guard(classCHARACTER *pCom)
{
    int ret = 0;
    int s0 = pCom->m665 >> 4;
    int s3 = pCom->m665 & 0xf;
    switch (pCom->m668) {
    case 0:
        pCom->m30 |= 1;
        if (s0 == 1)
            com_wep_ex_motion_set(pCom, 0, 0);
        else
            com_wep_ex_motion_set(pCom, 1, 0);
        Com_damage_guard_efc_set(pCom, s0);
        pCom->mpMotion->frame_add_set(353, 64);
        if (s3 != 0)
            pCom->m500 = -30.0f;
        else
            pCom->m500 = -18.0f;
        pCom->m668++;
    case 1:
        if (pCom->m500 != 0.0f) {
            Pos_set2((float (*)[4])((char *)pCom + 0x90), pCom->m4fe, 0.0f, 0.0f, pCom->m500);
            pCom->m500 = 0.75f + pCom->m500;
            if (pCom->m500 > 0.0f)
                pCom->m500 = 0.0f;
        }
        Dir_move(&pCom->mB2, pCom->m4fe, 256);
        if (pCom->m1 == 2 && damage_cancel_check(pCom) != 0)
            ret = 1;
        if (pCom->mpMotion->v1(0) != 0)
            ret = 1;
        break;
    }
    pCom->m20 |= 0x20000001ULL;
    return ret;
}

#endif
