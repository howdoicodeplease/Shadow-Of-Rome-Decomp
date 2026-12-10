// em23_damage_guard_invite  0x3d3770  (344 bytes)  from em23.cpp
// classEMNPC_CORE::em23_damage_guard_invite.  State 0 arms the guard invite
// (bumps m73b, clears the gp-slot counters, starts the EFC/motion with
// Com_damage_guard_efc_set, com_wep_ex_motion_set, the virtual motion m4 and
// frame_add_set, and Dir_move).  State 1 checks the motion end through the
// virtual m3 and tears the guard down when it returns non-zero.
//
// Case 0 deliberately has *no* break: it falls through into the state-1 check
// in the same call.  Adding a `break` emits retail's missing `b end; nop`
// pair and shifts the whole state-1 block by 8 bytes.  The motion object is a
// real `m21c` member (raw address casts make MWCC hoist `pEm+0x21c` into a
// saved register and grow the frame); retail reloads `lw a0,0x21c(s0)` at
// each virtual call.  The condition word uses `... != 0 ? 0x180 : 0x100` so
// MWCC emits retail's `li a1,0x180; li v0,0x100; movz`, not the inverted
// `movn` form.  The byte/short zero pair is the usual chained assignment.

extern unsigned char *DAT_004b1fe4 __attribute__((section(".sdata")));
extern unsigned char DAT_004e69e0[];

extern "C" void get_pl_work_adr(void *, int, float (*)[4]);
extern "C" void Com_damage_guard_efc_set(void *, int);
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" void damage_quit(void *, int);
extern "C" void Dir_move(short *, short, short);

class classMOTION_SPLINE {
public:
    virtual void m0();
    virtual int m3(int);
    virtual void m4(int, int);
    void frame_add_set(int, unsigned int);
};

class classEMNPC_CORE {
public:
    char pad20[0x20];
    unsigned long m20;
    char pad21c[0x21c - 0x28];
    classMOTION_SPLINE *m21c;
    char pad4c9[0x4c9 - 0x220];
    unsigned char m4c9;
    char pad4cd[0x4cd - 0x4ca];
    unsigned char m4cd;
    char pad4fe[0x4fe - 0x4ce];
    short m4fe;
    char pad73b[0x73b - 0x500];
    unsigned char m73b;
};

void em23_damage_guard_invite(classEMNPC_CORE *pEm)
{
    get_pl_work_adr(DAT_004e69e0, 0, 0);
    switch (pEm->m73b) {
    case 0:
        pEm->m73b++;
        DAT_004b1fe4[0x2c]++;
        DAT_004b1fe4[0x08] = 1;
        pEm->m4c9 = 49;
        Com_damage_guard_efc_set((void *)pEm, 1);
        com_wep_ex_motion_set((void *)pEm, 4, 189);
        pEm->m21c->m4(100, 64);
        pEm->m21c->frame_add_set(DAT_004b1fe4[0x24] != 0 ? 0x180 : 0x100,
                                 0);
        Dir_move((short *)((char *)pEm + 0xb2), pEm->m4fe, 0x1000);
    case 1:
        if (pEm->m21c->m3(0) != 0) {
            pEm->m4cd = 0;
            pEm->m4c9 = 0;
            damage_quit((void *)pEm, 1);
            DAT_004b1fe4[0x1d] =
                *(short *)(DAT_004b1fe4 + 0x1e) = 0;
            DAT_004b1fe4[0x2c] = 0;
            DAT_004b1fe4[0x09] = 37;
            *(int *)((char *)pEm + 0x738) = 1281;
        }
        break;
    }
    pEm->m20 |= 0x20000000UL;
}
