class classEM_CONTROLLER;
void Emc_env_flush_call(classEM_CONTROLLER* pCtrl)
{
    int base;
    switch (*(char *)(((char*)pCtrl + 0x63c))) {
    case 0:
        base = *(int *)(((char*)pCtrl + 0x640));
        *(unsigned char *)(base + 0xca5) = 0;
        *(unsigned int *)(base + 0xca8) = 0;
        break;
    case 1:
        base = *(int *)(((char*)pCtrl + 0x640));
        *(unsigned char *)(base + 0x4d1) = 0;
        *(unsigned int *)(base + 0x4d4) = 0;
        break;
    }
    return;
}
