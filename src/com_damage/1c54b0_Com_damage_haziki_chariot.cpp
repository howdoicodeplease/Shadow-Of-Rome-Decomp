// Recovered from com_damage.cpp: Com_damage_haziki_chariot at 0x1c54b0, 348 bytes.

#ifndef RECOVERED_COM_DAMAGE_HAZIKI_CHARIOT_CPP
#define RECOVERED_COM_DAMAGE_HAZIKI_CHARIOT_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};
class classCHARACTER {
public:
    char pad0[0x20];
    unsigned long long m20;
    char pad1[0x30 - 0x28];
    unsigned long long m30;
    char pad2[0x90 - 0x38];
    float m90;
    float m94;
    float m98;
    char pad3[0xb2 - 0x9c];
    short mB2;
    char pad4[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;
    char pad5[0x510 - 0x220];
    float m510;
    classCHARACTER *m514;
    char pad6[0x51c - 0x518];
    char *m51c;
    char pad7[0x668 - 0x520];
    signed char m668;

    void com_motion_rate_set(float rate, unsigned int attr);
};

extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" short Dir_get(float x1, float y1, float x2, float y2);
extern "C" int Dir_diff_get(int ang1, int ang2);
extern "C" int frame_no_get(classMOTION_SPLINE *, int);
extern "C" void haziki_se_call(classCHARACTER *, unsigned char);

int Com_damage_haziki_chariot(classCHARACTER *pCom)
{
    int ret = 0;
    switch (pCom->m668) {
    case 0: {
        int angle;
        if (pCom->m514 != 0)
            angle = Dir_get(pCom->m90, pCom->m98,
                            pCom->m514->m90, pCom->m514->m98);
        else
            angle = pCom->mB2;
        int sign = Dir_diff_get(pCom->mB2, angle);
        int frame1, frame2;
        if (sign < 0) {
            frame1 = 104;
            frame2 = 105;
        } else {
            frame1 = 106;
            frame2 = 107;
        }
        com_wep_ex_motion_set(pCom, 4, 208);
        pCom->mpMotion->frame_add_set(frame1, 80);
        pCom->mpMotion->frame_add_set(frame2 | (frame_no_get(pCom->mpMotion, 0) << 16), 1026);
        haziki_se_call(pCom, *(unsigned char *)(pCom->m51c + 2));
        pCom->m668++;
    }
    case 1:
        pCom->com_motion_rate_set(pCom->m510, 2);
        if (pCom->mpMotion->v1(0) != 0)
            ret = 1;
        break;
    }
    pCom->m30 |= 0x400;
    return ret;
}

#endif
