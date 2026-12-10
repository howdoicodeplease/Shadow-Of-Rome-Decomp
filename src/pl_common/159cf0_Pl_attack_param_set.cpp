class classPLAYER;

void Pl_attack_param_set(classPLAYER* pPlayer, unsigned int a1, unsigned int a2)
{
    if ((a2 & 0xc) != 0) {
        *(unsigned char *)(((char*)pPlayer + 0x6c7)) = 30;
    } else {
        if (*(int *)(((char*)pPlayer + 0x6cc)) == 0) {
            *(unsigned char *)(((char*)pPlayer + 0x6c9)) = 0;
        } else {
            *(unsigned char *)(((char*)pPlayer + 0x6c9)) =
                *(unsigned char *)(((char*)pPlayer + 0x6c9)) + 1;
        }
        if ((a2 & 0x100) == 0) {
            *(int *)(((char*)pPlayer + 0x14)) =
                *(unsigned char *)(((char*)pPlayer + 0x14)) + 0x2f00;
        }
        *(unsigned char *)(((char*)pPlayer + 0x6c6)) = 0;
        *(unsigned char *)(((char*)pPlayer + 0x6c7)) = 0;
    }
    if ((a2 & 0x800) != 0) {
        *(unsigned char *)(((char*)pPlayer + 0x6c8)) = 0;
    } else {
        *(unsigned char *)(((char*)pPlayer + 0x6c8)) = 3;
    }
    *(int *)(((char*)pPlayer + 0x6cc)) = a2;
    *(unsigned char *)(((char*)pPlayer + 0x6c4)) = a1;
    *(unsigned char *)(((char*)pPlayer + 0x6c5)) = 0;
}
