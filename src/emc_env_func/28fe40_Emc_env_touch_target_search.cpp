#ifndef RECOVERED_EMC_ENV_TOUCH_TARGET_SEARCH_CPP
#define RECOVERED_EMC_ENV_TOUCH_TARGET_SEARCH_CPP

// Recovered from emc_env_func.cpp: Emc_env_touch_target_search at
// 0x28fe40, 376 bytes.  State 1 of the controller (+0x63c) looks for a touch
// target on the +0x640 model: a +0x4c4 bit 0x40 gated +0x790 work whose +1 type
// is 8; a +0x2a8 work when the +0x294|+0x296 mask has bit 3; +0x29c when the
// +0x452 type and mask both have bit 0; and +0x2a4/+0x2a0 when the mask has bit
// 2/1, the type includes 1 << work+0x450 and controller +0xba9 is zero.  On a
// hit it ORs 8 into +0x706, then (unless +0x708 already has 8) ORs 8 into +0x704
// and stores the found pointer at +0x6b0.  The `and` must be written
// `type & (1 << work->m450)` for retail's operand order.

class TOUCH_WORK {
public:
    unsigned char m0;
    unsigned char m1;
    char pad0[0x450 - 2];
    unsigned char m450;
};

class classCHARACTER {
public:
    char pad0[0x294];
    unsigned short m294;
    unsigned short m296;
    char pad1[0x29c - 0x298];
    TOUCH_WORK *m29c;
    TOUCH_WORK *m2a0;
    TOUCH_WORK *m2a4;
    TOUCH_WORK *m2a8;
    char pad2[0x452 - 0x2ac];
    unsigned char m452;
    char pad3[0x4c4 - 0x453];
    unsigned int m4c4;
    char pad4[0x790 - 0x4c8];
    TOUCH_WORK *m790;
};

class classEM_CONTROLLER {
public:
    char pad0[0x63c];
    signed char m63c;
    char pad1[0x640 - 0x63d];
    classCHARACTER *mpObj;
    char pad2[0x6b0 - 0x644];
    TOUCH_WORK *m6b0;
    char pad3[0x704 - 0x6b4];
    unsigned short m704;
    unsigned short m706;
    unsigned short m708;
    char pad4[0xba9 - 0x70a];
    signed char mba9;
};

int Emc_env_touch_target_search(classEM_CONTROLLER *pCtrl)
{
    int found = 0;

    switch (pCtrl->m63c) {
    case 0:
        break;
    case 1: {
        classCHARACTER *pObj = pCtrl->mpObj;
        TOUCH_WORK *pFound = 0;
        unsigned int mask;

        if (pObj->m4c4 & 0x40) {
            TOUCH_WORK *p = pObj->m790;
            if (p != 0 && p->m1 == 8) {
                found = 1;
                pFound = p;
            }
        }
        mask = pObj->m294 | pObj->m296;
        if (mask & 8) {
            TOUCH_WORK *p = pObj->m2a8;
            if (p != 0) {
                pFound = p;
                found = 1;
            }
        }
        unsigned char type = pObj->m452;
        if ((type & 1) && (mask & 1)) {
            pFound = pObj->m29c;
            found = 1;
        }
        if (mask & 4) {
            TOUCH_WORK *p = pObj->m2a4;
            if (p != 0 && (type & (1 << p->m450)) && pCtrl->mba9 == 0) {
                found = 1;
                pFound = p;
            }
        }
        if (mask & 2) {
            TOUCH_WORK *p = pObj->m2a0;
            if (p != 0 && (type & (1 << p->m450)) && pCtrl->mba9 == 0) {
                found = 1;
                pFound = p;
            }
        }
        if (found == 0)
            break;
        pCtrl->m706 |= 8;
        if (!(pCtrl->m708 & 8)) {
            pCtrl->m704 |= 8;
            pCtrl->m6b0 = pFound;
        }
        break;
    }
    }
    return found;
}

#endif
