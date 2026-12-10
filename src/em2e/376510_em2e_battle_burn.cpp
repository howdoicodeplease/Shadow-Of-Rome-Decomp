extern "C" void retail_em2e_set_action__FP13classEMNPC_EXUc(void*, int);

class classEMNPC_EX;
void em2e_battle_burn(classEMNPC_EX* pEm)
{
    bool bVar1;

    if ((*(unsigned long *)(((char*)pEm + 0x20)) & 0x20000000000) == 0) {
        if (*(int *)(((char*)pEm + 0x520)) != 0) {
            bVar1 = true;
            *(unsigned int *)(((char*)pEm + 0x738)) = 0x101;
        }
        else {
            *(unsigned int *)(((char*)pEm + 0x738)) = 0x102;
            bVar1 = true;
        }
    }
    else {
        bVar1 = false;
    }
    if ((!bVar1) && (*(unsigned char *)(((char*)pEm + 0x739)) != 0)) {
        retail_em2e_set_action__FP13classEMNPC_EXUc((void*)(pEm), (int)(0x33));
    }
    return;
}
