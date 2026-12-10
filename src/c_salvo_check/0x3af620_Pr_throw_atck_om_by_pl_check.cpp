class classOM;
classOM* Pr_throw_atck_om_by_pl_check(classOM* pOm, unsigned long cond)
{
    classOM* pv;

    if (((*(unsigned long *)(((char*)pOm + 0x30)) & cond) != 0) &&
        ((pv = *(classOM **)(((char*)pOm + 0x480))) != 0)) {
        return pv;
    }
    return 0;
}
