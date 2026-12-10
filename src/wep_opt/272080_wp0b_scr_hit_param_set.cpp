// Recovered from wep_opt.cpp: wp0b_scr_hit_param_set at 0x272080, 208 bytes.
// switch case 0,1/3,2 order

// Recovered from wp0b.cpp: wp0b_scr_hit_param_set at 0x272080, 208 bytes.

#ifndef RECOVERED_WP0B_SCR_HIT_PARAM_SET_CPP
#define RECOVERED_WP0B_SCR_HIT_PARAM_SET_CPP

class classWEAPON {
public:
    char pad0;
    unsigned char mGroup;
    unsigned char mId;
    char pad3[0x15 - 3];
    unsigned char m15;
    char pad16[0x1a - 0x16];
    unsigned char m1a;
    char pad1b[0x90 - 0x1b];
    float mPos[4];
    char padA0[0x244 - 0xa0];
    unsigned int m244;
    unsigned int m248;
    char pad24c[0x384 - 0x24c];
    classWEAPON *m384;
    char pad388[0x399 - 0x388];
    unsigned char m399;
    char pad39a[0x550 - 0x39a];
    signed char m550;
};

void Set_wep_smoke(float *, classWEAPON *, unsigned short);
void se_call_setid_com(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);

void wp0b_scr_hit_param_set(classWEAPON* pWep)
{
    float v[4];
    pWep->m244 = 0;
    pWep->m248 = 0;
    pWep->m384 = pWep;
    pWep->m399 = 8;
    pWep->m15 = 0;
    switch (pWep->m1a & 0xf) {
    case 0:
        break;
    case 1:
    case 3:
        v[2] = 110.0f;
        v[3] = 1.0f;
        v[0] = 0.0f;
        v[1] = 0.0f;
        Set_wep_smoke(v, pWep, 0x80);
        break;
    case 2:
        break;
    }
    if (pWep->m550 != -2) {
        se_call_setid_com(0x110c0600, (unsigned int)pWep, pWep->mGroup, pWep->mId, pWep->mPos, 0, 0, 0);
    }
}

#endif
