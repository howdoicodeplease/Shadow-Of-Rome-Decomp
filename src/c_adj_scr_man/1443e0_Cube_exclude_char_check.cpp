extern "C" int ext_00103280(int, int, int);
extern "C" void retail_Vu0_make_matrix_Y__FPA4_fs(void*, int);
extern "C" int retail_Cube_exclude_char_check__FPA4_fPfPfi(void*, void*, void*, int);

int Cube_exclude_char_check(float* pos, int rot, float* rad0, float* rad1, int dir)
{

  int iVar1;
  unsigned char auStack_40 [64];
  
  retail_Vu0_make_matrix_Y__FPA4_fs((void*)(auStack_40), (int)((short)rot));
  ext_00103280((int)(void*)(auStack_40), (int)(void*)(auStack_40), (int)(pos));
  iVar1 = retail_Cube_exclude_char_check__FPA4_fPfPfi((void*)(auStack_40), (void*)(rad0), (void*)(rad1), (int)(dir));
  return iVar1;

}
