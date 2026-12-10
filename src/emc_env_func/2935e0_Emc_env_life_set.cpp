class classEM_CONTROLLER;
int Emc_env_life_set(classEM_CONTROLLER* pCtrl, int life)
{
    int base;
    int max;
    switch (*(char *)(((char*)pCtrl + 0x63c))) {
    case 0:
        base = *(int *)(((char*)pCtrl + 0x640));
        max = *(short *)(base + 0x40);
        if (max < life) {
            life = max;
        }
        *(short *)(base + 0x42) = (short)life;
        break;
    case 1:
        base = *(int *)(((char*)pCtrl + 0x640));
        max = *(short *)(base + 0x380);
        if (max < life) {
            life = max;
        }
        *(short *)(base + 0x382) = (short)life;
        break;
    }
    return 0;
}
