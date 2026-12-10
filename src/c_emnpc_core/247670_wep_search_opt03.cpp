class classWEAPON_OBJ {
public:
    char pad0[0x450];
    unsigned char m450;
    char pad1[0x100];
};

class classWEAPON {
public:
    char pad0[0x388];
    classWEAPON_OBJ *mp388;
    char pad1[0x397 - 0x38c];
    signed char mKind;
    char pad2[0x100];
};

class classEMNPC_CORE;

int wep_search_opt03(classEMNPC_CORE *pCore, classWEAPON *pWep,
                     unsigned long id)
{
    signed char kind = pWep->mKind;
    if (kind != 10) {
        if (kind != 6) goto R0;
    }
    if ((long)id == -1) {
        return 1;
    }
    classWEAPON_OBJ *p = pWep->mp388;
    if (p == 0) goto R0;
    int c = p->m450;
    if ((long)c != (long)id) goto R0;
    return 1;
R0:
    return 0;
}
