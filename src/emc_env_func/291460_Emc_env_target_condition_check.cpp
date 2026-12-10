#ifndef RECOVERED_EMC_ENV_TARGET_CONDITION_CHECK_CPP
#define RECOVERED_EMC_ENV_TARGET_CONDITION_CHECK_CPP

// Recovered from emc_env_func.cpp: Emc_env_target_condition_check at
// 0x291460, 288 bytes.  State 1 (controller +0x63c) builds an override cascade
// from the +0x20 qword flags of pChr and the model (+0x640) +0x294|+0x296 mask:
// 0xa -> 7; 0x04000000 -> 2, or 1 when pChr+0x4c9 is nonzero, plus 8 when bit 3
// is set; 0x20000000 -> 1; type 0 with mask bit 0 or type 2 with bit 2 -> 6;
// 0xc0000000 -> 3; +0x30 bits 0x4fe -> 4 and 0x18 -> 5.  State 0/default return
// 0.  The model/flags/mask loads must stay inside case 1 and the 2/1 choice is
// `result = 2; if (m4c9 != 0) result = 1;` so MWCC places the 2 in the beqz
// delay; a `?:` if-converts to movz.

class classCHARACTER {
public:
    unsigned char m0;
    unsigned char m1;
    char pad0[0x20 - 2];
    unsigned long long m20;
    unsigned long long m28;
    unsigned long long m30;
    char pad1[0x294 - 0x38];
    unsigned short m294;
    unsigned short m296;
    char pad2[0x4c9 - 0x298];
    signed char m4c9;
};

class classEM_CONTROLLER {
public:
    char pad0[0x63c];
    signed char m63c;
    char pad1[0x640 - 0x63d];
    classCHARACTER *mpObj;
};

int Emc_env_target_condition_check(classEM_CONTROLLER *pCtrl,
                                   classCHARACTER *pChr)
{
    switch (pCtrl->m63c) {
    case 0:
        break;
    case 1: {
        classCHARACTER *pObj = pCtrl->mpObj;
        unsigned long long flags = pChr->m20;
        unsigned int mask = pObj->m294 | pObj->m296;
        int result = 0;

        if (flags & 0xa)
            result = 7;
        if (flags & 0x04000000) {
            result = 2;
            if (pChr->m4c9 != 0)
                result = 1;
            if (flags & 8)
                result = 8;
        }
        if (flags & 0x20000000)
            result = 1;
        if ((pChr->m1 == 0 && (mask & 1)) ||
            (pChr->m1 == 2 && (mask & 4)))
            result = 6;
        if (flags & 0xc0000000UL)
            result = 3;
        if (pChr->m30 & 0x4fe)
            result = 4;
        if (pChr->m30 & 0x18)
            result = 5;
        return result;
    }
    }
    return 0;
}

#endif
