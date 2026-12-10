class classEM_CONTROLLER;
void Emc_env_damage_point_rate_set(classEM_CONTROLLER* pCtrl, int ratio)
{
    signed char state = *(unsigned char *)(((char*)pCtrl + 0x63c));
    if (state != 1) {
        switch (state) {
        case 0:
            *(short *)(*(int *)(((char*)pCtrl + 0x640)) + 0xcf0) = (short)ratio;
            break;
        }
        goto Lend;
    }
    *(short *)(*(int *)(((char*)pCtrl + 0x640)) + 0x662) = (short)ratio;
Lend:
    return;
}
