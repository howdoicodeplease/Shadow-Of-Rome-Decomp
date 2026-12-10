int Dir_diff_get(int ang1, int ang2)
{
  int n;

  ang1 = (ang2 & 0xfffU) - (ang1 & 0xfffU);
  if ((unsigned int)(ang1 + 0x800U) > 0x1000U) {
    n = -ang1;
    ang1 = (n ^ 0xfffU) + 1;
  }
  return ang1;
}
