class classWEAPON;
void Wp77_prog(classWEAPON* pWep)
{
  if (*(int *)((char*)pWep + 900) != 0) {
    if (*(unsigned char *)(*(int *)((char*)pWep + 900) + 2) == '\x17') {
      *(unsigned short *)((char*)pWep + 6) = *(unsigned short *)((char*)pWep + 6) & 0xfffd;
    }
    else {
      *(unsigned short *)((char*)pWep + 6) = *(unsigned short *)((char*)pWep + 6) | 2;
    }
  }
  else {
    *(unsigned short *)((char*)pWep + 6) = *(unsigned short *)((char*)pWep + 6) | 2;
  }
    return;
}
