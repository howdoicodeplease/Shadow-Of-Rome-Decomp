// Recovered from com_attack.cpp: Com_attack_rolling at 0x1dfe40, 780 bytes.
// dz before dx; position from target minus dist*sin/cos

// Recovered from com_attack.cpp: Com_attack_rolling at 0x1dfe40, 780 bytes.
// Rolling round the target: every frame faces the target.  State 0 picks the
// roll side (motion 0xae3 left, 0xae4 right) from the target's relative
// direction, stores the starting direction difference and sets condition bits
// 31 and 40.  State 1 steps forward until the difference changes sign.
// State 2 turns towards the target's facing and places the character on the
// circle round the target at its current distance.  The return is the motion's
// end flag.

#ifndef RECOVERED_COM_ATTACK_ROLLING_CPP
#define RECOVERED_COM_ATTACK_ROLLING_CPP

class classOBJ_MODEL;
class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};

class classCHARACTER {
public:
    unsigned char _pad_0[32];
    unsigned long mCondition; // +0x20
    unsigned char _pad_28[104];
    float mPos[4] __attribute__((aligned(16))); // +0x90
    unsigned char _pad_a0[18];
    short mb2; // +0xb2
    unsigned char _pad_b4[360];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    unsigned char _pad_220[685];
    unsigned char m4cd; // +0x4cd
    unsigned char _pad_4ce[70];
    classCHARACTER *mpTarget; // +0x514
    unsigned char _pad_518[220];
    short m5f4; // +0x5f4
    unsigned char _pad_5f6[43];
    signed char m621; // +0x621
    short mCom_attack_timer; // +0x622
    signed char mCom_attack_rno0; // +0x624
};

extern float DAT_004232f0[];

extern "C" short Dir_get(float, float, float, float);
extern "C" int Dir_diff_get(int, int);
extern "C" void com_wep_ex_motion_set(classCHARACTER *, int, int);
extern "C" void Pos_set(classOBJ_MODEL *, float, float, float);
extern "C" int Dir_move(short *, short, short);
extern "C" float sqrtf(float);

int Com_attack_rolling(classCHARACTER *pCom)
{
    classCHARACTER *pTgt = pCom->mpTarget;

    pCom->mb2 = Dir_get(pCom->mPos[0], pCom->mPos[2], pTgt->mPos[0], pTgt->mPos[2]);
    switch (pCom->mCom_attack_rno0) {
    case 0: {
        int mot;
        if (Dir_diff_get(pTgt->mb2, Dir_get(pTgt->mPos[0], pTgt->mPos[2], pCom->mPos[0], pCom->mPos[2])) < 0) {
            pCom->m621 = 0;
            mot = 0xe3;
        } else {
            mot = 0xe4;
            pCom->m621 = 1;
        }
        com_wep_ex_motion_set(pCom, 0, 0);
        pCom->mpMotion_spline->frame_add_set(mot | 0xa00, 64);
        pCom->m5f4 = Dir_diff_get(pCom->mb2, pTgt->mb2);
        pCom->mCom_attack_timer = 0;
        pCom->mCom_attack_rno0++;
        pCom->mCondition |= 0x10080000000UL;
        break;
    }
    case 1: {
        int diff;
        Pos_set((classOBJ_MODEL *)pCom, 0.0f, 0.0f, 5.0f);
        diff = Dir_diff_get(pCom->mb2, pTgt->mb2);
        if ((diff > 0 && pCom->m5f4 < 0) || (diff < 0 && pCom->m5f4 > 0))
            pCom->mCom_attack_rno0++;
        else
            pCom->m5f4 = diff;
        break;
    }
    case 2: {
        float dist;
        Pos_set((classOBJ_MODEL *)pCom, 0.0f, 0.0f, 5.0f);
        {
            float dz = pTgt->mPos[2] - pCom->mPos[2];
            float dx = pTgt->mPos[0] - pCom->mPos[0];
            dist = sqrtf(dx * dx + dz * dz);
        }
        if (pCom->m621 == 0) {
            if (Dir_diff_get(pCom->mb2, pTgt->mb2) < 0) {
                Dir_move(&pCom->mb2, pTgt->mb2, 96);
                pCom->mPos[0] = pTgt->mPos[0] - dist * DAT_004232f0[pCom->mb2 & 0xfff];
                pCom->mPos[2] = pTgt->mPos[2] - dist * DAT_004232f0[(pCom->mb2 + 0x400) & 0xfff];
            }
        } else {
            if (Dir_diff_get(pCom->mb2, pTgt->mb2) > 0) {
                Dir_move(&pCom->mb2, pTgt->mb2, 96);
                pCom->mPos[0] = pTgt->mPos[0] - dist * DAT_004232f0[pCom->mb2 & 0xfff];
                pCom->mPos[2] = pTgt->mPos[2] - dist * DAT_004232f0[(pCom->mb2 + 0x400) & 0xfff];
            }
        }
        break;
    }
    }
    pCom->m4cd = 1;
    return pCom->mpMotion_spline->v1(0) != 0;
}

#endif
