class classEM_CONTROLLER;
void Emc_env_manage_flag_set(classEM_CONTROLLER* pCtrl, unsigned int flag)
{
    signed char state = *(unsigned char *)(((char*)pCtrl + 0x63c));
    if (state != 1) {
        switch (state) {
        case 0:
            *(unsigned int *)(*(int *)(((char*)pCtrl + 0x640)) + 0xc98) = flag;
            break;
        }
        goto Lend;
    }
    *(unsigned int *)(*(int *)(((char*)pCtrl + 0x640)) + 0x734) = flag;
Lend:
    return;
}
