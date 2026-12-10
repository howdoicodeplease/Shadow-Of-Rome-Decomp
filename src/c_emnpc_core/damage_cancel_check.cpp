class classMOTION_SPLINE {
public:
    unsigned int seq_get(unsigned int work_attr);
};

class classEMNPC_CORE {
public:
    unsigned char pad0[0x21c];
    classMOTION_SPLINE* mpMotion_spline;
    unsigned char pad1[0x382 - 0x220];
    short m382;
    unsigned char pad2[0x710 - 0x384];
    int m710;
    unsigned char pad3[0x78b - 0x714];
    signed char m78b;
    int damage_cancel_check();
};

int classEMNPC_CORE::damage_cancel_check()
{
    if (m382 < 0) goto ret0;
    if (m78b == 0) goto ret0;
    unsigned long v = (m710 & 1) ? 0 : (mpMotion_spline->seq_get(0) & 0x20000UL);
    if (v) return 1;
ret0:
    return 0;
}
