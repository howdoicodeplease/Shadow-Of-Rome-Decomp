class classWEAPON {
public:
    char pad0[2];
    unsigned char m2;
};

class HIT_WORK {
public:
    char pad0[0x78];
    unsigned long long m78;
};

class classCHARACTER {
public:
    void com_damage_attr_adj(HIT_WORK* pHit);
};

void classCHARACTER::com_damage_attr_adj(HIT_WORK* pHit)
{
    classWEAPON* pWep_rh = *(classWEAPON **)((char*)this + 0x51c);
    classWEAPON* pWep_lh = *(classWEAPON **)((char*)this + 0x520);
    if ((pHit->m78 & 0x8000000000000000ULL) != 0
        && (pHit->m78 & 0x200000ULL) != 0) {
        if ((pWep_rh != 0 && pWep_rh->m2 == 0xd8)
            || (pWep_lh != 0 && pWep_lh->m2 == 0x10)) {
            pHit->m78 |= 0x80000ULL;
        }
    }
}
