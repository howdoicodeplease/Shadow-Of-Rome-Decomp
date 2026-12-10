class classEM_CONTROLLER;
void Emc_env_ctrl_attr2_set(classEM_CONTROLLER* pCtrl, int attr)
{
    signed char state = *(unsigned char *)(((char*)pCtrl + 0x63c));
    if (state != 1) {
        switch (state) {
        case 0:
            *(int *)(*(int *)(((char*)pCtrl + 0x640)) + 0xc64) = attr;
            break;
        }
        goto Lend;
    }
    *(int *)(*(int *)(((char*)pCtrl + 0x640)) + 0x714) = attr;
Lend:
    return;
}
