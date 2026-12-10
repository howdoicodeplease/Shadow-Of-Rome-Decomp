// Recovered from c_sndsys.cpp: Se_call_broken at 0x22b990, 200 bytes.
// inline_miner clean C

#ifndef RECOVERED_SE_CALL_BROKEN_CPP
#define RECOVERED_SE_CALL_BROKEN_CPP

// Se_call_broken (0x22b990)

class classWEAPON {
public:
    unsigned char _pad_0;
    unsigned char mId;              // +0x01
    unsigned char mKind;            // +0x02
    unsigned char _pad_3[0x90 - 3];
    float mPos[4];                  // +0x90
    unsigned char _pad_a0[0x384 - 0xa0];
    void *mpChar;                   // +0x384
};

unsigned char weapon_id_exchange_for_SE(unsigned char kind);
void se_call_setid_com(unsigned int id, unsigned int obj, unsigned char no, unsigned char wep, float *pPos,
                       unsigned int a, signed char b, unsigned char c);

extern void *DAT_004e6e60;

void Se_call_broken(classWEAPON *pWep)
{
    unsigned char wep_id;

    wep_id = weapon_id_exchange_for_SE(pWep->mKind);
    if (pWep->mpChar == 0) {
        se_call_setid_com(0x17000600, (unsigned int)pWep, pWep->mId, wep_id, pWep->mPos, 0, 0, 0);
    } else if (DAT_004e6e60 == pWep->mpChar) {
        se_call_setid_com(0x17000600, (unsigned int)pWep, pWep->mId, wep_id, pWep->mPos, 0, 0, 0);
    } else {
        se_call_setid_com(0x35000600, (unsigned int)pWep, pWep->mId, wep_id, pWep->mPos, 0, 0, 0);
    }
}

#endif
