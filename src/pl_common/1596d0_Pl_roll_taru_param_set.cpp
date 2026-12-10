extern "C" void retail_status_set__11classWEAPONFi(void*, int);

class classPLAYER;
class classWEAPON;
unsigned int Pl_roll_taru_param_set(classPLAYER* pPl, classWEAPON* pWep)
{

  retail_status_set__11classWEAPONFi((void*)(pWep), (int)(0xb));
  *(unsigned char *)(((char*)pWep + 0x399)) = 6;
  *(void **)(((char*)pWep + 900)) = pPl;
  *(unsigned char *)(((char*)pWep + 0x1b)) = 0;
  *(unsigned int *)(((char*)pPl + 0x14)) = *(unsigned char *)(((char*)pPl + 0x14)) + 0x1002e00;
  *(void **)(((char*)pPl + 0x514)) = pWep;
  return 1;

}
