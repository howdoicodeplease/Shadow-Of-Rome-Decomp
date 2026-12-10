extern "C" int ext_00103030(int, int, int);
extern "C" void retail_Vu0_make_matrix_XYZ_ntrans__FPA4_fPs(void*, void*);
extern "C" void retail_Vu0_make_matrix_Y__FPA4_fs(void*, short);

class classMOTION_SPLINE {
public:
    void null_dir_y_hosei(short tgt_dir_y);
};

void classMOTION_SPLINE::null_dir_y_hosei(short tgt_dir_y)
{
    unsigned int* self = (unsigned int*)this;

  int iVar1;
  unsigned char auStack_40 [64];
  
  iVar1 = *(int *)(((char*)self + 0x50));
  retail_Vu0_make_matrix_Y__FPA4_fs((void*)(auStack_40), (short)((*(short *)(iVar1 + 0x62) - tgt_dir_y) & 0xfff));
  ext_00103030((int)(*(unsigned int *)(iVar1 + 0x80)), (int)(void*)(auStack_40), (int)(*(unsigned int *)(iVar1 + 0x80)));
  *(short *)(iVar1 + 0x62) = tgt_dir_y;
  retail_Vu0_make_matrix_XYZ_ntrans__FPA4_fPs((void*)((void *)(iVar1 + 0x10)), (void*)((void *)(iVar1 + 0x60)));
  *(unsigned int *)(iVar1 + 0x4c) = 0x3f800000;
  return;

}
