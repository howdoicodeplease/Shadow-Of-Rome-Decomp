extern "C" int retail_arm_enable_check__15classEMNPC_COREFi(void*, int);
class classEM_CONTROLLER;
int Emc_env_arm_enable_check(classEM_CONTROLLER* pCtrl, int arm)
{
    int r = 1;
    switch (*(char *)(((char*)pCtrl + 0x63c))) {
    case 0:
        r = 1;
        break;
    case 1:
        r = retail_arm_enable_check__15classEMNPC_COREFi((void*)(*(void **)(((char*)pCtrl + 0x640))), arm);
        break;
    default:
        r = 1;
        break;
    }
    return r;
}
