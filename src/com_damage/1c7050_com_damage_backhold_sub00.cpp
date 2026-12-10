// Recovered from com_damage.cpp: com_damage_backhold_sub00 at 0x1c7050, 696 bytes.
// small clean C

// com_damage_backhold_sub00  0x1c7050  (696 bytes)
// Start of being grabbed from behind by pHold_char. Fails (0) when the
// holder cannot hold. When the holder is not attacking, pCom only plays its
// struggle motion (or the stand motion while it can still act), sounds the
// grab once and goes to reaction 5. Otherwise pCom copies the holder's
// motion and frame, faces it with a small random turn, takes over its speed
// (half the vertical one), plays the death and grab sounds and switches to
// the back-hold damage. Returns -1 for an unknown body type, else 1.

#ifndef RECOVERED_COM_DAMAGE_BACKHOLD_SUB00_CPP
#define RECOVERED_COM_DAMAGE_BACKHOLD_SUB00_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void set(unsigned int no, int blend);
    int motion_no_get(unsigned int);
    unsigned int frame_no_get(unsigned int);
};

class classCHARACTER {
public:
    char pad0[1];
    unsigned char m1;               // +0x1
    unsigned char m2;               // +0x2
    char pad3[0x20 - 0x3];
    unsigned long m20;              // +0x20
    char pad28[0x30 - 0x28];
    unsigned long m30;              // +0x30
    char pad38[0x90 - 0x38];
    float mPos[4];                  // +0x90
    char pada0[0xb2 - 0xa0];
    short mB2;                      // +0xb2
    char padb4[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    char pad220[0x244 - 0x220];
    float m244;                     // +0x244
    float m248;                     // +0x248
    char pad24c[0x382 - 0x24c];
    short m382;                     // +0x382
    char pad384[0x3a6 - 0x384];
    short m3a6;                     // +0x3a6
    char pad3a8[0x448 - 0x3a8];
    unsigned long m448;             // +0x448
    char pad450[0x48c - 0x450];
    unsigned char m48c;             // +0x48c
    char pad48d;
    unsigned char m48e;             // +0x48e
    char pad48f[0x4c8 - 0x48f];
    unsigned char m4c8;             // +0x4c8
    char pad4c9[0x4cd - 0x4c9];
    unsigned char m4cd;             // +0x4cd
    char pad4ce[0x665 - 0x4ce];
    signed char m665;               // +0x665
    char pad666[0x668 - 0x666];
    signed char m668;               // +0x668
    void com_damage_change(int, int, int);
};

extern unsigned int DAT_004ec270;

#define RAND_STEP() \
    (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

void se_call_setid_com(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
unsigned char com_damage_die_se_set(classCHARACTER *);

int com_damage_backhold_sub00(classCHARACTER *pCom, classCHARACTER *pHold_char)
{
    unsigned int motion0;
    int frame0;
    int flag;

    flag = 0;
    if (!(pHold_char->m20 & 0x200000)) {
        pCom->m48c = 0;
        pCom->m48e = 0;
        pCom->m4cd = 0;
        pCom->m4c8 = 0;
        if (!(pHold_char->m30 & 0x4fe)) {
            if (pCom->m382 < 0) {
                switch (pCom->m448 & 7) {
                case 0:
                case 1:
                case 3:
                    motion0 = 118;
                    frame0 = 0;
                    break;
                case 2:
                    motion0 = 115;
                    frame0 = 150;
                    break;
                default:
                    return -1;
                }
                pCom->mpMotion->set((motion0 | 0xa00) | (frame0 << 16), 64);
                if (!(pCom->m3a6 & 0x8000)) {
                    se_call_setid_com(0x100090f, (unsigned int)pCom, pCom->m1, pCom->m2, pCom->mPos, 0, 0, 0);
                    pCom->m3a6 |= 0x8000;
                }
            } else {
                pCom->mpMotion->set(0x10000370, 64);
            }
            pCom->m30 |= 2;
            pCom->m668 = 5;
        } else {
            motion0 = (unsigned char)pHold_char->mpMotion->motion_no_get(0) | 0x300;
            frame0 = pHold_char->mpMotion->frame_no_get(0);
            pCom->mpMotion->set(motion0 | (frame0 << 16), 64);
            pCom->mB2 = pHold_char->mB2 + (RAND_STEP() & 0xff) - 128;
            pCom->m4c8 = 1;
            pCom->m244 = pHold_char->m244;
            pCom->m248 = pHold_char->m248 / 2.0f;
            com_damage_die_se_set(pCom);
            se_call_setid_com(0x900090d, (unsigned int)pCom, pCom->m1, pCom->m2, pCom->mPos, 0, 0, 0);
            if (!(pCom->m448 & 7))
                pCom->com_damage_change(44, 2, 54);
            else
                pCom->com_damage_change(2, 2, 54);
            pCom->m665 = pHold_char->m665;
            pCom->m30 |= 4;
        }
    flag = 1;
    }
    return flag;
}

#endif
