// Recovered from pl10.cpp: Pl10_attack_ck at 0x282610, 408 bytes.
// OpenCode recovery, verified and registered by group 1

// Recovered from pl10.cpp: Pl10_attack_ck at 0x282610, 408 bytes.
// Attack-command gate for the pl10 player states.
// Verified byte-exact (0 words, 408/408 bytes) 2026-12-05. Not registered.
// Build: --rodata 0x4a02f0; defsyms for the four Pl_attack_ck_cmd_* helpers.

#ifndef RECOVERED_PL10_ATTACK_CK_CPP
#define RECOVERED_PL10_ATTACK_CK_CPP

class classPLAYER {
public:
    unsigned char _pad_0[0x28];
    unsigned long mCondition;       // +0x28
    unsigned char _pad_30[0x6c8 - 0x30];
    unsigned char m6c8;             // +0x6c8
    unsigned char _pad_6c9[0x6cc - 0x6c9];
    unsigned int m6cc;              // +0x6cc
    short m6d0;                     // +0x6d0
};

extern "C" unsigned int Pl_attack_ck_cmd_drop(classPLAYER *);
extern "C" unsigned int Pl_attack_ck_cmd_reserve(classPLAYER *);
extern "C" unsigned int Pl_attack_ck_cmd_appeal(classPLAYER *, int);
extern "C" unsigned int Pl_attack_ck_cmd_item(classPLAYER *, int);

unsigned int Pl10_attack_ck(classPLAYER * pPl, unsigned int type)
{
    int flag;

    if ((pPl->mCondition & 0x80) && pPl->m6d0 != 0) {
        return 0;
    }

    switch (type) {
    case 0:
        if (Pl_attack_ck_cmd_drop(pPl)) {
            return 1;
        }
        flag = Pl_attack_ck_cmd_reserve(pPl);
        if (flag) {
            return flag;
        }
        flag = Pl_attack_ck_cmd_appeal(pPl, 1);
        if (flag) {
            return flag;
        }
        flag = Pl_attack_ck_cmd_item(pPl, 0);
        if (flag) {
            return flag;
        }
        break;
    case 1:
    case 2:
    case 3:
        flag = Pl_attack_ck_cmd_drop(pPl);
        if (flag) {
            return flag;
        }
        if (pPl->m6cc & 0xc) {
            return (unsigned int)-1;
        }
        flag = Pl_attack_ck_cmd_appeal(pPl, 1);
        if (flag) {
            return flag;
        }
        flag = Pl_attack_ck_cmd_item(pPl, 0);
        if (flag) {
            return flag;
        }
        break;
    case 4:
        flag = Pl_attack_ck_cmd_item(pPl, 1);
        if (flag) {
            return flag;
        }
        break;
    case 5:
        break;
    case 6:
        if (pPl->m6c8 != 0) {
            flag = Pl_attack_ck_cmd_appeal(pPl, 1);
            if (flag) {
                return flag;
            }
        }
        break;
    case 7:
        break;
    }
    return 0;
}

#endif
