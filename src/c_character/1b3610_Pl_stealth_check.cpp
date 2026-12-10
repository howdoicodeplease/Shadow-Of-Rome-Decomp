class classOBJ_MODEL;

int Pl_stealth_check(classOBJ_MODEL* pModel)
{
    if (*(unsigned char *)(((char*)pModel + 1)) == 0 &&
        *(unsigned char *)(((char*)pModel + 2)) == 23 &&
        (*(unsigned long *)(((char*)pModel + 0x20)) & 0xb00) != 0) {
        return 1;
    }
    return 0;
}
