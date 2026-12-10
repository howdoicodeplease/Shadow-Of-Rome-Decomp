typedef struct QWORD {
    unsigned long a;
    unsigned long b;
} QWORD;

QWORD* CreatPacketLineF5(unsigned int* pOt, QWORD* pMem)
{
    int iVar1;
    unsigned long uVar4;
    unsigned long uVar3;
    unsigned int uVar2;
    iVar1 = *(int *)(((char*)pOt + 4));
    *(unsigned long *)pMem = 0x7400000000008001UL;
    *(unsigned int *)(((char*)pMem + 8)) = 0x4444410;
    uVar2 = *(unsigned int *)(((char*)pOt + 8));
    uVar4 = *(unsigned long *)(((char*)pOt + 0x10));
    uVar3 = *(unsigned long *)(((char*)pOt + 0x18));
    *(unsigned long *)(((char*)pMem + 0x10)) = (long)iVar1 & 0x7ff;
    *(unsigned int *)(((char*)pMem + 0x18)) = uVar2;
    *(unsigned long *)(((char*)pMem + 0x20)) = uVar4;
    *(unsigned long *)(((char*)pMem + 0x28)) = uVar3;
    uVar4 = *(unsigned long *)(((char*)pOt + 0x28));
    uVar3 = *(unsigned long *)(((char*)pOt + 0x30));
    *(unsigned long *)(((char*)pMem + 0x30)) = *(unsigned long *)(((char*)pOt + 0x20));
    *(unsigned long *)(((char*)pMem + 0x38)) = uVar4;
    *(unsigned long *)(((char*)pMem + 0x40)) = uVar3;
    return (QWORD *)(((char*)pMem + 0x50));
}
