class classEM_CONTROLLER;
void Emc_env_suspicion_level_set(classEM_CONTROLLER* pCtrl, int level)
{
    if (level < 0) {
        level = 0;
    }
    if (3 < level) {
        level = 3;
    }
    switch (*(char *)(((char*)pCtrl + 0x63c))) {
    case 0:
        *(char *)(*(int *)(((char*)pCtrl + 0x640)) + 0xcc0) = (char)level;
        break;
    case 1:
        *(char *)(*(int *)(((char*)pCtrl + 0x640)) + 0x75f) = (char)level;
        break;
    }
    return;
}
