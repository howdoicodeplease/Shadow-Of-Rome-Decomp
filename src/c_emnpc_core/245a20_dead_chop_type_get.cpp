// Recovered from c_emnpc_core.cpp: dead_chop_type_get at 0x245a20, 312 bytes.
// dead_chop_type_get

#ifndef RECOVERED_DEAD_CHOP_TYPE_GET_CPP
#define RECOVERED_DEAD_CHOP_TYPE_GET_CPP

// classEMNPC_CORE::dead_chop_type_get at 0x245a20 (312 bytes, c_emnpc_core.cpp).

struct classCONFIGDATA {
    char pad0[3];
    unsigned char mAge_limit;
};

extern classCONFIGDATA Configdata;

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x458];
    unsigned long mType;                 // +0x458
    unsigned char _pad_460[0x534 - 0x460];
    int m534;                            // +0x534
    int m538;                            // +0x538
    unsigned char _pad_53c[0x6e8 - 0x53c];
    unsigned int mParts_group_rest_flag; // +0x6e8
    unsigned char _pad_6ec[0x710 - 0x6ec];
    unsigned int mCtrl_attr;             // +0x710
    int dead_chop_type_get(void);
};

int classEMNPC_CORE::dead_chop_type_get(void)
{
    unsigned int flag;

    if (Configdata.mAge_limit & 0x10)
        return -1;
    if (!(mCtrl_attr & 0x100000))
        return -1;
    switch (mType & 0x70000000) {
    case 0:
    case 0x20000000:
    case 0x30000000:
        return -1;
    }
    flag = mParts_group_rest_flag;
    switch (flag) {
    case 1:
    case 2:
    case 4:
    case 8:
    case 16:
        return -1;
    }
    if ((flag & 2) && !m538)
        return 2;
    if ((flag & 1) && !m534)
        return 1;
    if (flag & 4)
        return 0;
    if ((flag & 0x18) == 0x18)
        return 3;
    return -1;
}

#endif
