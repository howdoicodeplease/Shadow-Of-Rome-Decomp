class classEMNPC_EX;
int Npc01_vase_hold_check(classEMNPC_EX* pNpc)
{
    int iVar1;

    if ((*(int *)(((char*)pNpc + 0x51c)) != 0) &&
        ((*(unsigned long *)(*(int *)(((char*)pNpc + 0x51c)) + 0x4e8) & 0x40000000000000) != 0)) {
        iVar1 = 1;
    }
    else {
        iVar1 = 0;
    }
    return iVar1;
}
