// Recovered from com_attack.cpp: com_attack_bow_sub00 at 0x1e1340, 304 bytes.
// small thread: com_attack_bow_sub00

#ifndef RECOVERED_COM_ATTACK_BOW_SUB00_CPP
#define RECOVERED_COM_ATTACK_BOW_SUB00_CPP

// com_attack_bow_sub00  0x1e1340  (304 bytes)
// Bow attack, first stage: start the draw motion (238) and the aiming
// pose (239 up / 240 down), and slow the motion by the aim angle.

#define ABS(x) (((x) < 0) ? -(x) : (x))

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(unsigned int motion, unsigned int attr);
    unsigned char motion_no_get(unsigned int no);
    unsigned int frame_no_get(unsigned int no);
};

class classCHARACTER {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup; // +0x1
    unsigned char _pad_2[0x21c - 2];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    unsigned char _pad_220[0x50c - 0x220];
    short mDir_x_throw; // +0x50c
    void com_wep_ex_motion_set(int a, int b);
    void com_motion_rate_set(float rate, unsigned int no);
};

int Dir_value_get(int);

void com_attack_bow_sub00(classCHARACTER *pCom)
{
    unsigned int motion1;
    unsigned int frame0;

    frame0 = (pCom->mpMotion_spline->motion_no_get(0) == 238) ? 0 : 10;
    motion1 = (pCom->mDir_x_throw < 2048) ? 239 : 240;
    pCom->com_wep_ex_motion_set(1, 0);
    pCom->mpMotion_spline->set((frame0 << 8) | 238, (pCom->mGroup == 0 ? 0x40 : 0) | 0x10);
    pCom->mpMotion_spline->set(motion1 | (frame0 << 8) | (pCom->mpMotion_spline->frame_no_get(0) << 16),
                               (pCom->mGroup == 0 ? 0x400 : 0) | 2);
    pCom->com_motion_rate_set(ABS(Dir_value_get(pCom->mDir_x_throw)) / 512.0f, 2);
}

#endif
