class classEM_CONTROLLER;
void Emc_env_map_color_set(classEM_CONTROLLER* pCtrl, int color)
{
    signed char state = *(unsigned char *)(((char*)pCtrl + 0x63c));
    if (state != 1) {
        switch (state) {
        case 0:
            *(char *)(*(int *)(((char*)pCtrl + 0x640)) + 0x87) = (char)color;
            break;
        }
        goto Lend;
    }
    *(char *)(*(int *)(((char*)pCtrl + 0x640)) + 0x4d3) = (char)color;
Lend:
    return;
}
