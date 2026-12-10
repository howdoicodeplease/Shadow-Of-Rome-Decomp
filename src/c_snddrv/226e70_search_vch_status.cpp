// Recovered from c_snddrv.cpp: search_vch_status at 0x226e70, 212 bytes.
// group1 clean C

#ifndef RECOVERED_SEARCH_VCH_STATUS_CPP
#define RECOVERED_SEARCH_VCH_STATUS_CPP

// Recovered from c_snddrv.cpp: classSNDDRV::search_vch_status at 0x226e70, 212 bytes.
// Lists the voice channels playing this SE request (same id and serial)
// that are still keyed on in their core's status mask; the list goes to a
// global byte table ended by 0xff and the count is returned.

struct SE_ID {
    unsigned char m0;
    unsigned char m1;
    unsigned char m2;
    unsigned char m3;
};

struct SEREQ_ENTRY {
    unsigned char _pad_0[0x10];
    SE_ID mId;                      // +0x10
    int mSerial;                    // +0x14
};

struct SND_VCH {
    SE_ID mId;                      // +0x00
    int mSerial;                    // +0x04
    unsigned char _pad_8[0x40 - 0x8];
};

class classSNDDRV {
public:
    unsigned char _pad_0[0x23a0];
    SND_VCH mVch[48];               // +0x23a0
    unsigned char _pad_2fa0[0x31cc - 0x2fa0];
    unsigned int mStatus[2];        // +0x31cc
    unsigned int search_vch_status(SEREQ_ENTRY *pEntry);
};

extern unsigned char DAT_00504c20[];

unsigned int classSNDDRV::search_vch_status(SEREQ_ENTRY *pEntry)
{
    unsigned int num = 0;
    unsigned int i;
    SE_ID id;
    int serial;

    id.m0 = pEntry->mId.m0;
    id.m1 = pEntry->mId.m1;
    id.m2 = pEntry->mId.m2;
    id.m3 = pEntry->mId.m3;
    serial = pEntry->mSerial;

    for (i = 0; i < 48; i++) {
        if (*(int *)&mVch[i].mId == *(int *)&id && mVch[i].mSerial == serial) {
            if (i < 24) {
                if (mStatus[0] & (1 << i)) {
                    DAT_00504c20[num] = i;
                    num++;
                }
            } else if (mStatus[1] & (1 << (i - 24))) {
                DAT_00504c20[num] = i;
                num++;
            }
        }
    }
    DAT_00504c20[num] = 0xff;
    return num;
}

#endif
