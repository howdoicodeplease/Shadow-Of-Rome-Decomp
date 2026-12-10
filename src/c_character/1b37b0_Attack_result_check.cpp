// Recovered from c_character.cpp: Attack_result_check at 0x1b37b0, 480 bytes.
// inline_miner clean C

#ifndef RECOVERED_ATTACK_RESULT_CHECK_CPP
#define RECOVERED_ATTACK_RESULT_CHECK_CPP

// Attack_result_check (0x1b37b0): what an attack does against a guard.
// The attack level (attribute bits 35..39 of attr0) and the guard level
// (bits 53..55 of attr1) index attack_result_tbl: 0 = hit, 1 = guarded,
// 2 = no effect. A hit on a guard-through target counts as guarded; a
// guard with only bit 48 breaks on flag bit 0, a guard with neither bit
// 48 nor 49 breaks on attack level 0. Debug flag 0x400 makes all
// attacks have no effect.

extern unsigned int DAT_004be564;
extern unsigned char DAT_00437870[6][4];

int Attack_result_check(unsigned long attr0, unsigned long attr1, unsigned int flag)
{
    int attack_no;
    int guard_no;
    int result;

    if (DAT_004be564 & 0x400) {
        return 2;
    }
    if (attr0 & 0x8000000000UL) {
        attack_no = 5;
    } else if (attr0 & 0x4000000000UL) {
        attack_no = 4;
    } else if (attr0 & 0x2000000000UL) {
        attack_no = 3;
    } else if (attr0 & 0x1000000000UL) {
        attack_no = 2;
    } else if (attr0 & 0x800000000UL) {
        attack_no = 1;
    } else {
        attack_no = 0;
    }
    if (attr1 & 0x80000000000000UL) {
        guard_no = 3;
    } else if (attr1 & 0x40000000000000UL) {
        guard_no = 2;
    } else if (attr1 & 0x20000000000000UL) {
        guard_no = 1;
    } else {
        guard_no = 0;
    }
    result = DAT_00437870[attack_no][guard_no];
    switch (result) {
    case 0:
        if (attr1 & 0x2000000000000UL) {
            result = 1;
        }
        break;
    case 1:
        switch (attr1 & 0x3000000000000UL) {
        case 0:
            if (!attack_no) {
                result = 0;
            }
            break;
        case 0x1000000000000UL:
            if (flag & 1) {
                result = 0;
            }
            break;
        }
        break;
    }
    return result;
}

#endif
