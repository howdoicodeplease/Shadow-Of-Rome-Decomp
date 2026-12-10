class classWORK_CORE;

void Emc_env_char_group_set(classWORK_CORE* pWork, unsigned int group)
{
    if (pWork == 0) {
        return;
    }
    switch (*(unsigned char *)(((char*)pWork + 1))) {
    case 0:
    case 1:
    case 2:
        *(unsigned char *)(((char*)pWork + 0x450)) = group;
        break;
    case 0x40:
    case 0x41:
    case 0x42:
        *(unsigned char *)(((char*)pWork + 0x84)) = group;
        break;
    default:
        break;
    }
    return;
}
