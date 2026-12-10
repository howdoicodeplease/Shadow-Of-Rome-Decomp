// Recovered from c_emnpc_core.cpp: arm_type_get_attr_chop at 0x2462d0, 388 bytes.
// arm_type_get_attr_chop

#ifndef RECOVERED_ARM_TYPE_GET_ATTR_CHOP_CPP
#define RECOVERED_ARM_TYPE_GET_ATTR_CHOP_CPP

// classEMNPC_CORE::arm_type_get_attr_chop at 0x2462d0 (388 bytes, c_emnpc_core.cpp).

struct classCONFIGDATA {
    char pad0[3];
    unsigned char mAge_limit;  // +0x03
    char pad4[0x10 - 4];
    unsigned char m10;         // +0x10
};

extern classCONFIGDATA Configdata;

struct HIT_WORK;

struct DAMAGE_PARENT {
    unsigned char _pad_0[0xb2];
    short mDir;                          // +0xb2
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0xe0];
    void * mpBase;                       // +0xe0
    unsigned char _pad_e4[0x478 - 0xe4];
    DAMAGE_PARENT * mpDamage_parent;     // +0x478
    unsigned char _pad_47c[0x534 - 0x47c];
    int m534;                            // +0x534
    int m538;                            // +0x538
    unsigned char _pad_53c[0x6e8 - 0x53c];
    unsigned int mParts_group_rest_flag; // +0x6e8
    unsigned char _pad_6ec[8];
    unsigned int mChop_mask_parts_group_flag; // +0x6f4
    unsigned char _pad_6f8[0x760 - 0x6f8];
    unsigned int mFracture_flag;         // +0x760
    int arm_type_get_attr_chop(HIT_WORK * pHit_wk, int arm_type);
};

extern "C" int Dir_base_get(void *, int);

int classEMNPC_CORE::arm_type_get_attr_chop(HIT_WORK * pHit_wk, int arm_type)
{
    int type;

    type = -1;
    if (mpDamage_parent && !Dir_base_get(mpBase, mpDamage_parent->mDir))
        arm_type ^= 1;
    if (arm_type == 0) {
        if (!(mChop_mask_parts_group_flag & 1) && (mParts_group_rest_flag & 1)) {
            if (m534 || ((Configdata.mAge_limit & 2) && !Configdata.m10)) {
                if (!((Configdata.mAge_limit & 4) ? 1 : (mFracture_flag & 1)))
                    type = 6;
            } else {
                type = 1;
            }
        }
    } else {
        if (!(mChop_mask_parts_group_flag & 2) && (mParts_group_rest_flag & 2)) {
            if (m538 || ((Configdata.mAge_limit & 2) && !Configdata.m10)) {
                if (!((Configdata.mAge_limit & 4) ? 2 : (mFracture_flag & 2)))
                    type = 7;
            } else {
                type = 2;
            }
        }
    }
    return type;
}

#endif
