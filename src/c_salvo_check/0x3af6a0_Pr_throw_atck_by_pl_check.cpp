class classEMNPC_CORE;
class classOM;
classOM* Pr_throw_atck_by_pl_check(classEMNPC_CORE* pEm, unsigned long cond, int die_flag)
{
    classOM* pv;

    if (((*(unsigned long *)(((char*)pEm + 0x30)) & cond) != 0) &&
        (*(unsigned char *)(((char*)pEm + 0x450)) < 4) &&
        ((pv = *(classOM **)(((char*)pEm + 0x480))) != 0) &&
        (die_flag == -1 || *(signed char *)(((char*)pEm + 0x77c)) == die_flag)) {
        return pv;
    }
    return 0;
}
