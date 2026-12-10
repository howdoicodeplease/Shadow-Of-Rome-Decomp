extern "C" void retail_Pl_attack_param_set__FP11classPLAYERUiUi(void*, unsigned int, unsigned int);

class classPLAYER;

int Pl_attack_ck_cmd_german(classPLAYER* pPlayer)
{
    if ((*(int *)(((char*)pPlayer + 0x7f4)) & 0x60000) != 0) {
        retail_Pl_attack_param_set__FP11classPLAYERUiUi((void*)pPlayer, (unsigned int)6, (unsigned int)17);
        return 1;
    }
    return 0;
}
