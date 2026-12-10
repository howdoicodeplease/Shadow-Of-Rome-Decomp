class classTARGET_OBJ {
public:
    char pad0[0x4d1];
    signed char m4d1;
    char pad1[0x4d4 - 0x4d2];
    int m4d4;
    char pad2[0xca5 - 0x4d8];
    signed char mca5;
    char pad3[0xca8 - 0xca6];
    int mca8;
};

class classEM_CONTROLLER {
public:
    char pad0[0x63c];
    signed char m63c;
    char pad1[0x640 - 0x63d];
    classTARGET_OBJ *mp640;
    char pad2[0x6e0 - 0x644];
    int m6e0;
    char pad3[0x704 - 0x6e4];
    unsigned short m704;
    unsigned short m706;
    unsigned short m708;
    char pad4[0x70c - 0x70a];
    signed char m70c;
};

void Emc_env_call_target_search(classEM_CONTROLLER *pCtrl)
{
    int a3 = 0;
    int a2 = 0;
    switch (pCtrl->m63c) {
    case 0: {
        classTARGET_OBJ *p = pCtrl->mp640;
        a3 = p->mca5;
        a2 = p->mca8;
        break;
    }
    case 1: {
        classTARGET_OBJ *p = pCtrl->mp640;
        a3 = p->m4d1;
        a2 = p->m4d4;
        break;
    }
    }
    if (a3 == 0) {
        return;
    }
    if (a2 == 0) {
        return;
    }
    pCtrl->m706 |= 0x80;
    if ((pCtrl->m708 & 0x80) != 0) {
        return;
    }
    pCtrl->m704 |= 0x80;
    pCtrl->m6e0 = a2;
    pCtrl->m70c = (signed char)a3;
}
