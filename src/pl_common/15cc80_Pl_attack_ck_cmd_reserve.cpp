extern "C" void retail_Pl_attack_param_set__FP11classPLAYERUiUi(void*, unsigned int, unsigned int);

class classPLAYER;

int Pl_attack_ck_cmd_reserve(classPLAYER* pPlayer)
{
    int flags = *(int *)(((char*)pPlayer + 0x6cc));

    if ((flags & 0xc) != 0) {
        unsigned char a1 = *(unsigned char *)(((char*)pPlayer + 0x6c4));
        unsigned int a2 = (flags & ~0xcU) | ((flags & 0xcU) >> 2);
        retail_Pl_attack_param_set__FP11classPLAYERUiUi((void*)pPlayer, (unsigned int)a1, a2);
        return 1;
    }
    return 0;
}
