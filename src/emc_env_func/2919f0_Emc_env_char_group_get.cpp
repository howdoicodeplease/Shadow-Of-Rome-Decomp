class classWORK_CORE;

int Emc_env_char_group_get(classWORK_CORE* pWork)
{
    if (pWork == 0) {
        return -1;
    }
    switch (*(unsigned char *)(((char*)pWork + 1))) {
    case 0:
    case 1:
    case 2:
        return *(unsigned char *)(((char*)pWork + 0x450));
    case 0x40:
    case 0x41:
    case 0x42:
        return *(unsigned char *)(((char*)pWork + 0x84));
    default:
        return -1;
    }
}
