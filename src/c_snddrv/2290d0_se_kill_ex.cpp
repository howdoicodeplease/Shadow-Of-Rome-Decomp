// Recovered from c_snddrv.cpp: se_kill_ex at 0x2290d0, 316 bytes.
// group1 clean C

#ifndef RECOVERED_SE_KILL_EX_CPP
#define RECOVERED_SE_KILL_EX_CPP

// Recovered from c_snddrv.cpp: se_kill_ex at 0x2290d0, 316 bytes.
// Runs the queued SE kill requests, newest first: each one lists the voice
// channels still playing that SE and marks them for key-off in the core 0
// (channels 0-23) or core 1 (24-47) mask.

struct SE_GITR {
    unsigned char Group;
    unsigned char Id;
    unsigned char Type;
    unsigned char Req_no;
};

struct SEREQ_ENTRY {
    float Pro_pos[4];
    SE_GITR G_I_T_R;                // +0x10
    unsigned int Dis_id;            // +0x14
    unsigned int Flg;
    unsigned char Be_flg;
    unsigned char Slot_ID;
    signed char Par0;
    signed char Par1;
    unsigned int Par2;
    unsigned char _pad_24[0x50 - 0x24];
};

struct SEKILL_ENTRY {
    SE_GITR G_I_T_R;
    unsigned int Dis_id;
};

class classSNDDRV {
public:
    unsigned char _pad_0[0x2190];
    SEKILL_ENTRY Kill_entry_tbl[64];    // +0x2190
    unsigned char _pad_2390[0x3177 - 0x2390];
    unsigned char mKill_entry_num;      // +0x3177
    unsigned char _pad_3178[0x31c4 - 0x3178];
    unsigned int mKeyoff_core0;         // +0x31c4
    unsigned int mKeyoff_core1;         // +0x31c8
    unsigned int search_vch_status(SEREQ_ENTRY *pEntry);
    void se_kill_ex();
};

extern unsigned char DAT_00504c20[];

void classSNDDRV::se_kill_ex()
{
    SEREQ_ENTRY req;
    SEKILL_ENTRY *pKill;
    unsigned int num;
    unsigned int vch;

    if (mKill_entry_num == 0) {
        return;
    }
    while (mKill_entry_num != 0) {
        mKill_entry_num--;
        pKill = &Kill_entry_tbl[mKill_entry_num];
        req.G_I_T_R.Group = pKill->G_I_T_R.Group;
        req.G_I_T_R.Id = pKill->G_I_T_R.Id;
        req.G_I_T_R.Type = pKill->G_I_T_R.Type;
        req.G_I_T_R.Req_no = pKill->G_I_T_R.Req_no;
        req.Dis_id = pKill->Dis_id;
        num = search_vch_status(&req);
        while (num != 0) {
            num--;
            vch = DAT_00504c20[num];
            if (vch != 0xff) {
                if (vch > 23) {
                    mKeyoff_core1 |= 1 << (vch - 24);
                } else {
                    mKeyoff_core0 |= 1 << vch;
                }
            }
        }
    }
    mKill_entry_num = 0;
}

#endif
