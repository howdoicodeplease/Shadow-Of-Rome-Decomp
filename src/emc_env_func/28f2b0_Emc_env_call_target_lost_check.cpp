extern "C" void retail_target_unlock__18classEM_CONTROLLERFi(void*, int);

class classEM_CONTROLLER;

int Emc_env_call_target_lost_check(classEM_CONTROLLER* pCtrl)
{
    int* target;
    switch (*(signed char *)(((char*)pCtrl + 0x63c))) {
    case 0:
        break;
    default:
        break;
    case 1:
        target = *(int **)(((char*)pCtrl + 0x6e0));
        if (target == 0) {
            break;
        }
        int c = *(unsigned char *)(((char*)target + 0));
        if (c == 0 || ((unsigned char)c & 8) != 0 ||
            (*(unsigned long *)(((char*)target + 0x30)) & 0x400000000UL) != 0) {
            if ((*(unsigned short *)(((char*)pCtrl + 0x708)) & 0x80) != 0) {
                *(unsigned short *)(((char*)pCtrl + 0x70a)) =
                    *(unsigned short *)(((char*)pCtrl + 0x70a)) | 0x80;
            }
            retail_target_unlock__18classEM_CONTROLLERFi((void*)(pCtrl), (int)(0x80));
        }
        break;
    }
    return 0;
}
