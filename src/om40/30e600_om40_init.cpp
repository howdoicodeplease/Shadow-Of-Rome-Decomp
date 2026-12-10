extern unsigned int DAT_005524c4[];

class classOM {
public:
    unsigned char pad0[0x14];
    unsigned char s14;
    unsigned char s15;
    unsigned char s16;
    unsigned char s17;
    unsigned char flag18;
};
void om40_init(classOM* pOm)
{
  unsigned int one = 1;
  unsigned int v;

  pOm->s14 = one;
  pOm->s15 = one;
  pOm->s16 = 0;
  pOm->s17 = 0;
  v = pOm->flag18;
  if ((DAT_005524c4[v >> 5] & (one << (v & 0x1f))) != 0) {
    pOm->s14 = 2;
    pOm->s15 = 0;
    pOm->s16 = 0;
    pOm->s17 = 0;
  }
  *(unsigned short *)(((char*)pOm + 0x270)) = 0;
  *(unsigned short *)(((char*)pOm + 0x304)) = 0;
  return;

}
