// Recovered from c_weapon.cpp: weapon_move_equip at 0x1a5820, 896 bytes.
// weapon_move_equip

#ifndef RECOVERED_WEAPON_MOVE_EQUIP_CPP
#define RECOVERED_WEAPON_MOVE_EQUIP_CPP

#include "include/vu0.h"

class classCHARACTER;
class classITEM_DISP;
class classMODEL_BASE;

struct WEP_OFFSET_TBL {
    int id;
    float ofs[3];
    short rot[3];
    short pad;
};

class classWEAPON {
public:
    void weapon_move_equip(void);
};

#define B(p, o) (*(unsigned char *)((char *)(p) + (o)))
#define SB(p, o) (*(signed char *)((char *)(p) + (o)))
#define H(p, o) (*(short *)((char *)(p) + (o)))
#define W(p, o) (*(int *)((char *)(p) + (o)))
#define F(p, o) (*(float *)((char *)(p) + (o)))
#define WEP_SLOT(c, n) (((classWEAPON **)((char *)(c) + 0x51c))[n])

extern unsigned char ** DAT_00432c40[];
extern classITEM_DISP DAT_004ff610;

extern "C" int Wep_motion_id_search(classCHARACTER *, int);
extern "C" void com_wep_motion_set(classCHARACTER *);
extern "C" void get_item(classITEM_DISP *, unsigned int, classWEAPON *);
extern "C" int Wep_offset_id_get(unsigned int, int);
extern "C" void jnt_parent_reset_all(classMODEL_BASE *);
extern "C" void jnt_parent_set_dir(classMODEL_BASE *, unsigned char, classMODEL_BASE *, signed char, float, float, float, short, short, short);

static inline unsigned char jnt_get(classCHARACTER *c, unsigned char no) { return DAT_00432c40[B(c, 8)][B(c, 9)][no]; }

static inline void wep_motion_id_set(classWEAPON * pWep)
{
    classCHARACTER * pC = *(classCHARACTER **)((char *)pWep + 0x384);
    int id = Wep_motion_id_search(pC, B(pWep, 2));

    if (SB(pWep, 0x395) == 0) {
        B(pC, 0x4e3) = id;
    } else if (SB(pWep, 0x395) == 1) {
        B(pC, 0x4e4) = id;
    } else if (SB(pWep, 0x395) == 2) {
        B(pC, 0x4e5) = id;
    } else if (SB(pWep, 0x395) == 3) {
        B(pC, 0x4e6) = id;
    }
}

void classWEAPON::weapon_move_equip(void)
{
    classCHARACTER * pChr;
    WEP_OFFSET_TBL * pOfs_tbl;

    pChr = *(classCHARACTER **)((char *)this + 0x384);
    if (SB(this, 0x395) != SB(this, 0x396)) {
        WEP_SLOT(pChr, SB(this, 0x395)) = this;
        if (SB(this, 0x396) >= 0) {
            WEP_SLOT(pChr, SB(this, 0x396)) = 0;
        }
        if (SB(this, 0x395) == 0 || SB(this, 0x395) == 1) {
            wep_motion_id_set(this);
            com_wep_motion_set(pChr);
        } else if (SB(this, 0x395) == 2 || SB(this, 0x395) == 3) {
            wep_motion_id_set(this);
        }
        { unsigned char *t = DAT_00432c40[B(pChr, 8)][B(pChr, 9)]; B(this, 0x394) = t[SB(this, 0x395)]; }
        if (B(pChr, 1) == 0) {
            if (SB(this, 0x395) <= 1 || SB(this, 0x396) < 0) {
                if (SB(this, 0x398) != 2 || (SB(this, 0x396) != 2 && SB(this, 0x396) != 3)) {
                    get_item(&DAT_004ff610, B(this, 2), WEP_SLOT(pChr, SB(this, 0x395)));
                }
            }
        }
        if (*(unsigned long *)((char *)this + 0x4e8) & (0x2000UL << 32)) {
            B(pChr, 0x5d6) = H(this, 0x382);
        }
        if (SB(this, 0x395) == 2 || SB(this, 0x395) == 3) {
            pOfs_tbl = &(*(WEP_OFFSET_TBL **)((char *)this + 0x510))[Wep_offset_id_get(W(pChr, 0x448), 1)];
        } else {
            pOfs_tbl = &(*(WEP_OFFSET_TBL **)((char *)this + 0x510))[Wep_offset_id_get(W(pChr, 0x448), 0)];
        }
        if (pOfs_tbl) {
            F(this, 0x39c) = pOfs_tbl->ofs[0];
            F(this, 0x3a0) = pOfs_tbl->ofs[1];
            F(this, 0x3a4) = pOfs_tbl->ofs[2];
            H(this, 0x3a8) = pOfs_tbl->rot[0];
            H(this, 0x3aa) = pOfs_tbl->rot[1];
            H(this, 0x3ac) = pOfs_tbl->rot[2];
        } else {
            F(this, 0x39c) = 0.0f;
            F(this, 0x3a0) = 0.0f;
            F(this, 0x3a4) = 0.0f;
            H(this, 0x3a8) = 0;
            H(this, 0x3aa) = 0;
            H(this, 0x3ac) = 0;
        }
        jnt_parent_reset_all((classMODEL_BASE *)((char *)this + 0x50));
        jnt_parent_set_dir((classMODEL_BASE *)((char *)this + 0x50), 0, (classMODEL_BASE *)((char *)pChr + 0x50),
                           SB(this, 0x394), F(this, 0x39c), F(this, 0x3a0), F(this, 0x3a4),
                           H(this, 0x3a8), H(this, 0x3aa), H(this, 0x3ac));
        SB(this, 0x396) = SB(this, 0x395);
        W(this, 0x388) = 0;
    }
    if (B(pChr, 1) != 3) {
        B(this, 0x3e1) = 1;
    }
    sceVu0CopyVector((float *)((char *)this + 0x90), (float *)(*(char **)((char *)this + 0xe0) + 0x30));
    *(unsigned long long *)((char *)this + 0x20) |= 0x20ULL << 48;
}

#endif
