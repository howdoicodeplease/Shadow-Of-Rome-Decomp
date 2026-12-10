class classPLAYER;

int Pl_throw_ck(classPLAYER* pPlayer)
{
if ((*(int *)(0x552230) & 0x20000) == 0) return 0; if (*(unsigned char *)(((char*)pPlayer + 0x5d8)) != 0) return 0; if ((*(int *)(((char*)pPlayer + 0x7ec)) & 0x100000)) return 1; return 0;
}
