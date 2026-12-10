// Recovered from c_efc03.cpp: efc_set_pckt_gen_init at 0x179a20, 328 bytes.
// small thread: efc_set_pckt_gen_init

#ifndef RECOVERED_EFC_SET_PCKT_GEN_INIT_CPP
#define RECOVERED_EFC_SET_PCKT_GEN_INIT_CPP

// classEFC_SET_GENERATOR_MAIN::efc_set_pckt_gen_init  0x179a20  (328 bytes)  from c_efc03.cpp
// Allocate the draw packets for a generator effect: one packet for
// type 5, a mass packet for types 6, 9 and 10 (flagged when the effect
// is rotated, looping or has generator attributes).
// Returns 1 and sets the ready bit on success, 0 otherwise.

struct EFC_SET_DATA_GENERATOR {
    unsigned char _pad_0[3];
    unsigned char mPrim_num;        // +0x3
    unsigned char _pad_4[0x29 - 4];
    unsigned char mLoop_flag;       // +0x29
    unsigned char _pad_2a[0x46 - 0x2a];
    unsigned short mGen_attr;       // +0x46
};

class classEFFECT {
public:
    unsigned char _pad_0[3];
    unsigned char mType;            // +0x3
    unsigned char _pad_4[0x10 - 4];
    unsigned short mAttr;           // +0x10
    unsigned char _pad_12[0x26 - 0x12];
    unsigned short mRot;            // +0x26
    unsigned char _pad_28[0x90 - 0x28];
    EFC_SET_DATA_GENERATOR *mpData; // +0x90
    unsigned char _pad_94[0xa0 - 0x94];
    unsigned short mPacket_num;     // +0xa0
    unsigned int packet_malloc(unsigned char kind, unsigned short num, unsigned int size);
    unsigned int mass_packet_malloc(unsigned char kind, unsigned short num, unsigned int size,
                                    unsigned char prim, unsigned char share, unsigned char a);
};

class classEFC_SET_GENERATOR_MAIN : public classEFFECT {
public:
    unsigned int efc_set_pckt_gen_init(void);
};

unsigned int classEFC_SET_GENERATOR_MAIN::efc_set_pckt_gen_init(void)
{
    unsigned int type;
    unsigned int size;
    unsigned char share;

    switch (mType & 0xf) {
    case 5:
        type = 0;
        size = 96;
        break;
    case 6:
        type = 1;
        size = 96;
        break;
    case 9:
        type = 1;
        size = 128;
        break;
    case 10:
        type = 1;
        size = 128;
        break;
    default:
        return 0;
    }
    if (type == 0) {
        if (!packet_malloc(7, mPacket_num, size))
            return 0;
    } else {
        if ((mRot & 0xfff) != 0 || mpData->mLoop_flag != 0 || (mpData->mGen_attr & 0xf7ff) != 0)
            share = 1;
        else
            share = 0;
        if (!mass_packet_malloc(7, mPacket_num, size, mpData->mPrim_num, share, 0))
            return 0;
    }
    mAttr |= 1;
    return 1;
}

#endif
