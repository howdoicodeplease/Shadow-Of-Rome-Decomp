extern "C" void retail_target_unlock__18classEM_CONTROLLERFi(void*, int);

class classEM_CONTROLLER;

int Emc_env_om_target_lost_check(classEM_CONTROLLER* pCtrl)
{
    int* target;
    int found;

    switch (*(signed char *)(((char*)pCtrl + 0x63c))) {
    case 0:
        break;
    default:
        break;
    case 1:
        target = *(int **)(((char*)pCtrl + 0x6e4));
        found = 0;
        if (target == 0) {
            found = 1;
        }
        else {
            int c = *(unsigned char *)(((char*)target + 0));
            if (c == 0 || ((unsigned char)c & 8) != 0 ||
                (*(unsigned long *)(((char*)target + 0x30)) & 0x400000000UL) != 0) {
                found = 1;
            }
        }
        if (found != 0) {
            if ((*(unsigned short *)(((char*)pCtrl + 0x708)) & 0x200) != 0) {
                *(unsigned short *)(((char*)pCtrl + 0x70a)) =
                    *(unsigned short *)(((char*)pCtrl + 0x70a)) | 0x200;
            }
            retail_target_unlock__18classEM_CONTROLLERFi((void*)(pCtrl), (int)(0x200));
        }
        break;
    }
    return 0;
}
