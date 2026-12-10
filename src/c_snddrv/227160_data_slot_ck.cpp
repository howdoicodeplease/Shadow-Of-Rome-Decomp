#ifndef RECOVERED_C_SNDDRV_DATA_SLOT_CK_CPP
#define RECOVERED_C_SNDDRV_DATA_SLOT_CK_CPP

// Recovered from c_snddrv.cpp: classSNDDRV::data_slot_ck at 0x227160, 172 bytes.
// Walks mSe_entry_num (byte at 0x3171) SEREQ_ENTRY records at 0xd90 (80-byte
// stride).  An active entry with G_I_T_R != -1 clears pSlot and scans the 48
// 72-byte SLOT_MANAGER records for a matching 24-bit Group/Id/Type, then
// records the slot pointer, the mpSdt_adr table value and Slot_ID.  Entries
// with no match are deactivated.  The table must be accessed as the member
// array mTable so the index add stays ddu v1,v1,a0.

struct SND_DATA_SLOT {
    char pad0[0x10];
    unsigned int mId;
    char pad1[0x1c - 0x14];
    unsigned char mActive;
    unsigned char mIndex;
    char pad2[0x40 - 0x1e];
    unsigned int m40;
    unsigned int mSlot;
    char pad3[0x50 - 0x48];
};

struct SND_DATA {
    char pad0[0x1c];
    unsigned int mId;
    char pad1[0x48 - 0x20];
};

class classSNDDRV {
public:
    char pad0[0xd90];
    SND_DATA_SLOT mSlots[1];
    char pad1[0x2fd0 - 0xde0];
    unsigned int mTable[1];
    char pad2[0x3171 - 0x2fd4];
    unsigned char mSlotCount;

    void data_slot_ck();
};

void classSNDDRV::data_slot_ck()
{
    unsigned char *base = (unsigned char *)this;
    SND_DATA_SLOT *slot = (SND_DATA_SLOT *)(base + 0xd90);
    unsigned int cnt = mSlotCount;
    unsigned int i;
    unsigned long wid;

    do {
        if (slot->mActive != 0) {
            unsigned int id = slot->mId;

            slot->mSlot = 0;
            if (id != 0xffffffff) {
                wid = (unsigned long)id & 0xffffff;
                for (i = 0; i < 48; i++) {
                    SND_DATA *data = (SND_DATA *)(base + i * 72);

                    if (((unsigned long)data->mId & 0xffffff) == wid) {
                        slot->mSlot = (unsigned int)data;
                        slot->m40 = mTable[i];
                        slot->mIndex = (unsigned char)i;
                        i = 0x30;
                    }
                }
                if (slot->mSlot == 0)
                    slot->mActive = 0;
            }
        }
        slot = (SND_DATA_SLOT *)((unsigned char *)slot + 0x50);
    } while (--cnt);
}

#endif
