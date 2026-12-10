// trans  0x3e5080  (248 B)  from effanim.cpp
// Returns immediately when 0x4ea170 bit 28 is set.  For each of three 0x2c
// work slots: skip if m0 is null; call blt(i); skip when bit 23 is set; run
// the m1c timer state machine (reload from m28/m14 and bump m20, or decrement),
// then wrap m20 when it reaches mC.  Verified byte-exact.

extern unsigned int DAT_004ea170;

struct EFFANIM_WORK {
    int m0;
    char pad1[8];
    unsigned int mC;
    char pad2[4];
    int m14;
    char pad3[4];
    int m1c;
    int m20;
    char pad4[4];
    int m28;
};

class classEFFANIM {
public:
    EFFANIM_WORK mWork[3];
    void blt(unsigned int);
    void trans();
};

void classEFFANIM::trans()
{
    if (DAT_004ea170 & 0x10000000)
        return;
    for (unsigned int i = 0; i < 3; i++) {
        EFFANIM_WORK *w = &mWork[i];
        if (w->m0 == 0)
            continue;
        blt(i);
        if (DAT_004ea170 & 0x00800000)
            continue;
        if (w->m1c == 0) {
            w->m1c = w->m28;
            if (w->m14 == 0)
                ++w->m20;
            else {
                w->m1c = w->m14;
                ++w->m20;
            }
        } else {
            --w->m1c;
        }
        if (w->m20 >= w->mC)
            w->m20 = 0;
    }
}
