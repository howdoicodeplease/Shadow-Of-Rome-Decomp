class classPLAYER;

unsigned long Pl_crouch_ck(classPLAYER* pPlayer)
{
    if ((*(unsigned long *)(((char*)pPlayer + 0x448)) & 0xc0) != 0) {
        if ((*(int *)(0x552230) & 0x40000) == 0) {
            return 0;
        }
    } else {
        if ((*(int *)(0x552230) & 0x10000) == 0) {
            return 0;
        }
    }
    {
        short v = *(short *)(((char*)pPlayer + 0x6d0));
        if (v != 0) {
            return (unsigned long)(((long)v << 48) >> 48);
        }
    }
    return (*(int *)(((char*)pPlayer + 0x7ec)) & 0x800000) != 0;
}
