class classEM_CONTROLLER;

int Emc_env_com_motion_end_term_set(classEM_CONTROLLER* pCtrl)
{
    int* work = *(int **)(((char*)pCtrl + 0xb54));

    switch (*(int *)(((char*)work + 0x5c))) {
    case 0:
        break;
    case 1:
    case 2:
        *(short *)(((char*)pCtrl + 0xb70)) = *(int *)(((char*)work + 0x60));
        break;
    default:
        return 0;
    }
    return 1;
}
