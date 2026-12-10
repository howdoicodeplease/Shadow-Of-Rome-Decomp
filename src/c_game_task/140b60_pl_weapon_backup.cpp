// pl_weapon_backup  0x140b60  (172 B)  from game_task.cpp
// If bit 30 of 0x4ea16c is set, return.  When the 0x552654 flag is clear,
// back up the global player into slot 0; otherwise walk the 0x4e69e0 list
// and back up each node player into slot[mPad_no] of the table at
// 0x4be200 (slots start at +0x138, stride 0x88).  Using a symbol for the
// table (rather than a literal 0x4be338) makes MWCC emit retail's
// lui/addiu pair.  Verified byte-exact.

#include "include/recovered_types.h"

struct PL_CMN_DATA {
    char pad[0x88];
};

struct BACKUP_TABLE {
    char pad[0x138];
    PL_CMN_DATA slots[16];
};

struct BACKUP_NODE {
    BACKUP_NODE *next;
    classPLAYER *player;
};

class classGAME_TASK {
public:
    void pl_weapon_backup_sub(PL_CMN_DATA *, classPLAYER *);
    void pl_weapon_backup();
};

extern BACKUP_TABLE DAT_004be200;
extern BACKUP_NODE *DAT_004e69e0;
extern unsigned char DAT_00552654;
extern unsigned int DAT_004ea16c;
extern classPLAYER *DAT_004e6e60;

void classGAME_TASK::pl_weapon_backup()
{
    if (DAT_004ea16c & 0x40000000)
        return;
    BACKUP_NODE *p = DAT_004e69e0;
    if (DAT_00552654 == 0) {
        pl_weapon_backup_sub(&DAT_004be200.slots[0], DAT_004e6e60);
        return;
    }
    if (p != 0) {
        do {
            classPLAYER *pl = p->player;
            pl_weapon_backup_sub(&DAT_004be200.slots[pl->mPad_no], pl);
            p = p->next;
        } while (p != 0);
    }
}
