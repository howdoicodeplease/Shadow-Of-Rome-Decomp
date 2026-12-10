class classEMNPC_CORE;

class classENEMY_MAN {
public:
    int atck_permit_check(classEMNPC_CORE* pEm);
};

extern int DAT_004e6e60;

int classENEMY_MAN::atck_permit_check(classEMNPC_CORE* pEm)
{
    if (*(int *)((char *)pEm + 0x514) != DAT_004e6e60)
        return 1;
    if (*(short *)((char *)this + 0x1b2) < 2)
        return 1;
    if (*(signed char *)((char *)this + 0x1b4) == 0)
        return 0;
    if (*(short *)((char *)this + 0x1ba) > 0)
        return 0;
    return (*(signed char *)((char *)this + 0x1b4) != 0) ? 1 : 0;
}
