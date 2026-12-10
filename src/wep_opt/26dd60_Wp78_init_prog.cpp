class classWEAPON;
void Wp78_init_prog(classWEAPON* pWep)
{
  unsigned int v = *(unsigned int*)0x4ec270;
  unsigned int doubled = v * 2;
  unsigned int hi = v >> 31;
  v = (doubled + hi + 1) ^ 0x873ca9e5;
  *(unsigned int*)0x4ec270 = v;
  *(unsigned char *)(((char*)pWep + 4)) = (unsigned char)(v % 0xb + 1);
}
