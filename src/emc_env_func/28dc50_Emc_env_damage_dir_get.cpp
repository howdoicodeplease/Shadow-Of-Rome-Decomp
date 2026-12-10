class classEM_CONTROLLER;
int Emc_env_damage_dir_get(classEM_CONTROLLER* pCtrl)
{
    switch (*(char *)(((char*)pCtrl + 0x63c))) {
    case 0:
        return 0;
    case 1:
        return *(unsigned short *)(*(int *)(((char*)pCtrl + 0x640)) + 0x468) + 0x800 & 0xfff;
    }
    return 0;
}
