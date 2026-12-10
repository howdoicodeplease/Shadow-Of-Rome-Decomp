class classEM_CONTROLLER;
int Emc_env_life_max_set(classEM_CONTROLLER* pCtrl, int life)
{
    unsigned int uVar2 = (unsigned int)life;
    signed char state = *(signed char *)(((char*)pCtrl + 0x63c));
    if (state != 1) {
        switch (state) {
        case 0:
            {
                int q = *(int *)(((char*)pCtrl + 0x640));
                *(unsigned short *)(q + 0x42) = (unsigned short)uVar2;
                *(unsigned short *)(q + 0x40) = (unsigned short)uVar2;
            }
            break;
        }
        goto Lend;
    }
    {
        int p = *(int *)(((char*)pCtrl + 0x640));
        *(unsigned short *)(p + 0x382) = (unsigned short)uVar2;
        *(unsigned short *)(p + 0x380) = (unsigned short)uVar2;
    }
Lend:
    return 0;
}
