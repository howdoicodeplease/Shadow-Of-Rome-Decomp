// Recovered from c_adj_scr_man.cpp: add_fence_model at 0x145290, 248 bytes.

#ifndef RECOVERED_ADD_FENCE_MODEL_CPP
#define RECOVERED_ADD_FENCE_MODEL_CPP

extern "C" int ext_00103280(int, int, int);
extern "C" void retail_Vu0_make_matrix_Y__FPA4_fs(void*, int);
extern "C" int retail_add_fence_model__16classADJ_SCR_MANFP14classWORK_COREP19ADJ_SCR_PRIM_HANDLEPA4_fffffffii(void*, void*, void*, void*, float, float, float, float, float, float, int, int);
typedef struct ADJ_SCR_PRIM_HANDLE ADJ_SCR_PRIM_HANDLE;

class classWORK_CORE;
class classADJ_SCR_MAN {
public:
    unsigned int add_fence_model(classWORK_CORE* pParent, ADJ_SCR_PRIM_HANDLE* pHandle, float* pos, int rot, float x0, float z0, float x1, float z1, float offset, float height, int type, int set_flag);
};

unsigned int classADJ_SCR_MAN::add_fence_model(classWORK_CORE* pParent, ADJ_SCR_PRIM_HANDLE* pHandle, float* pos, int rot, float x0, float z0, float x1, float z1, float offset, float height, int type, int set_flag)
{
    unsigned int* self = (unsigned int*)this;

  unsigned int uVar1;
  unsigned char auStack_40 [64];
  
  retail_Vu0_make_matrix_Y__FPA4_fs((void*)(auStack_40), (int)((short)rot));
  ext_00103280((int)(void*)(auStack_40), (int)(void*)(auStack_40), (int)(pos));
  uVar1 = retail_add_fence_model__16classADJ_SCR_MANFP14classWORK_COREP19ADJ_SCR_PRIM_HANDLEPA4_fffffffii((void*)(self), (void*)(pParent), (void*)(pHandle), (void*)(auStack_40), (x0), (z0), (x1), (z1), (offset), (height), (int)(type), (int)(set_flag));
  return uVar1;

}

#endif
