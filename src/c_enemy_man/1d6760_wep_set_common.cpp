// Recovered from c_enemy_man.cpp: wep_set_common at 0x1d6760, 400 bytes.

#ifndef RECOVERED_WEP_SET_COMMON_CPP
#define RECOVERED_WEP_SET_COMMON_CPP

// Sibling clone of unit_wep_set_common (0x1d5fc0) onto wep_set_common (0x1d6760) by tools/siblings.py.
// Calls, globals and immediates were mapped from the aligned retail code;
// check the substitutions (README.md) before trusting names.

// Recovered from c_enemy_man.cpp: wep_set_common at 0x1d5fc0, 336 bytes.
// wep_set_common

#ifndef RECOVERED_UNIT_WEP_SET_COMMON_CPP
#define RECOVERED_UNIT_WEP_SET_COMMON_CPP

// wep_set_common at 0x1d6760, 400 bytes (template: classENEMY_MAN::wep_set_common
// for classEMNPC_UNIT at 0x1d5fc0). This overload takes classEMNPC_CORE and
// returns the equipped classWEAPON; weapon id 12 equips with arg 30, others -1.

class classWORK_MAN;
class classWEAPON;

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x390];
    float mWep_pos[4];                  // +0x390
};

class classENEMY_MAN {
public:
    unsigned char _pad_0[582];
    signed char mWep_equip_enable_limit; // +0x246
    classWEAPON *wep_set_common(classEMNPC_CORE * pEm, unsigned int equip_info, unsigned int * pEquip, unsigned int parts);
};

extern unsigned long DAT_00434570[];
extern unsigned int DAT_004ec270;
#define RAND_STEP() (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)
extern int DAT_004e69e0 __attribute__((section(".data")));

extern "C" int work_num_get(classWORK_MAN *, int, unsigned int);
extern "C" int Wep_break_able_check(unsigned long);
extern "C" classWEAPON *weapon_equip(classEMNPC_CORE *, int, int, int, int, float *, int);

classWEAPON *classENEMY_MAN::wep_set_common(classEMNPC_CORE * pEm, unsigned int equip_info, unsigned int * pEquip, unsigned int parts)
{
    unsigned int wep_info;
    unsigned int wep_id;
    unsigned int wep_kind;
    unsigned int wep_type;
    unsigned long equip;
    unsigned int num;
    classWEAPON *pWep = 0;

    num = equip_info & 0xf;
    if (num) {
        wep_info = pEquip[RAND_STEP() % num];
        wep_id = (wep_info >> 16) & 0xff;
        wep_kind = (wep_info >> 8) & 0xff;
        wep_type = wep_info & 0xff;
        if (wep_id != 255) {
            equip = DAT_00434570[wep_id];
            if (mWep_equip_enable_limit >= 0 && work_num_get((classWORK_MAN *)&DAT_004e69e0, 4, -1) > mWep_equip_enable_limit) {
                if ((equip & 0x100000000UL) || Wep_break_able_check(equip))
                    return 0;
            }
            if (wep_kind == 255)
                wep_kind = 255;
            if (wep_id == 12)
                pWep = weapon_equip(pEm, wep_id, wep_type, wep_kind, parts, pEm->mWep_pos, 30);
            else
                pWep = weapon_equip(pEm, wep_id, wep_type, wep_kind, parts, pEm->mWep_pos, -1);
        }
    }
    return pWep;
}

#endif

#endif
