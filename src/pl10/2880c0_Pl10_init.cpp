extern short DAT_004be348[];
extern short DAT_004be34a[];
extern short DAT_004be34c[];
extern short DAT_004be34e[];

class classPLAYER;
void Pl10_init(classPLAYER* pPl)
{
  *(short *)(((char*)pPl + 0x380)) =
       DAT_004be34a[*(unsigned char *)(((char*)pPl + 0x6c2)) * 68];
  *(short *)(((char*)pPl + 0x382)) =
       DAT_004be348[*(unsigned char *)(((char*)pPl + 0x6c2)) * 68];
  *(short *)(((char*)pPl + 0x384)) =
       DAT_004be34e[*(unsigned char *)(((char*)pPl + 0x6c2)) * 68];
  *(short *)(((char*)pPl + 0x388)) =
       DAT_004be34c[*(unsigned char *)(((char*)pPl + 0x6c2)) * 68];
  *(unsigned int *)(((char*)pPl + 0x300)) = 0x43250000;
  *(unsigned short *)(((char*)pPl + 0x304)) = 0x3c;
  *(unsigned short *)(((char*)pPl + 0x5e4)) = 1000;
  *(short *)(((char*)pPl + 0x5e8)) = -1;
  *(unsigned short *)(((char*)pPl + 0x386)) = 0;
  if (*(unsigned char *)(((char*)pPl + 2)) != 0x11) {
    *(unsigned long *)(((char*)pPl + 0x448)) = 0x2041;
  }
  else {
    *(unsigned long *)(((char*)pPl + 0x448)) = 0x2081;
  }
  return;

}
