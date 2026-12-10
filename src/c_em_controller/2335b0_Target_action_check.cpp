// Recovered from c_em_controller.cpp: Target_action_check at 0x2335b0, 592 bytes.
// group3 clean C

#ifndef RECOVERED_TARGET_ACTION_CHECK_CPP
#define RECOVERED_TARGET_ACTION_CHECK_CPP

class classWEAPON {
public:
    char pad0[2];
    unsigned char mNo;
};

class classCHARACTER {
public:
    char pad0;
    unsigned char m1;
    unsigned char m2;
    char pad1[0x20 - 3];
    unsigned long m20;
    char pad2[0x30 - 0x28];
    unsigned long m30;
    char pad3[0x51c - 0x38];
    classWEAPON *mp51c;
    classWEAPON *mp520;
};

extern short *DAT_004b0b2c[];

int Target_action_check(classCHARACTER *pObj, int act)
{
    int type = act & 0xff000000;
    unsigned int sub = act & 0xffffff;
    short *p;
    unsigned short no;

    switch (type) {
    case 0:
        switch (sub) {
        case 0:
            if (pObj->m20 & 0x80000000)
                return 1;
            break;
        case 1:
            if (pObj->m20 & 8)
                return 1;
            break;
        case 2:
            if (pObj->m20 & 0x2000000)
                return 1;
            break;
        case 3:
            if (!(pObj->m20 & 0x40))
                return 1;
            break;
        case 4:
            if (pObj->m30 & 0x500000008UL)
                return 1;
            break;
        case 5:
            if (pObj->m20 & 0x0004000000000000UL)
                return 1;
            break;
        }
        break;
    case 0x1000000:
        if (!pObj->m1 && pObj->m2 == sub)
            return 1;
        break;
    case 0x2000000:
        if (!pObj->m1 && pObj->mp51c && (no = pObj->mp51c->mNo) != 183) {
            if (sub == 0)
                return 1;
            p = DAT_004b0b2c[sub];
            while (*p != -1) {
                if (*p == no)
                    return 1;
                p++;
            }
        }
        break;
    case 0x3000000:
        if (!pObj->m1 && pObj->mp520 && (no = pObj->mp520->mNo) != 183) {
            if (sub == 0)
                return 1;
            p = DAT_004b0b2c[sub];
            while (*p != -1) {
                if (*p == no)
                    return 1;
                p++;
            }
        }
        break;
    }
    return 0;
}

#endif
