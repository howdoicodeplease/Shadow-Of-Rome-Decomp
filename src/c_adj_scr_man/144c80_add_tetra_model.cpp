extern "C" int ext_00103280(int, int, int);
extern "C" void retail_Vu0_make_matrix_Y__FPA4_fs(void*, int);
extern "C" int retail_add_tetra_model__16classADJ_SCR_MANFP14classWORK_COREP19ADJ_SCR_PRIM_HANDLEPA4_fPfPfii(void*, void*, void*, void*, void*, void*, int, int);
typedef struct ADJ_SCR_PRIM_HANDLE ADJ_SCR_PRIM_HANDLE;

class classWORK_CORE;
class classADJ_SCR_MAN {
public:
    unsigned int add_tetra_model(classWORK_CORE* pParent, ADJ_SCR_PRIM_HANDLE* pHandle, float* pos, int rot, float* rad0, float* rad1, int type, int no_bottom);
};

unsigned int classADJ_SCR_MAN::add_tetra_model(classWORK_CORE* pParent, ADJ_SCR_PRIM_HANDLE* pHandle, float* pos, int rot, float* rad0, float* rad1, int type, int no_bottom)
{
    unsigned int* self = (unsigned int*)this;

  unsigned int uVar1;
  unsigned char auStack_40 [64];
  
  retail_Vu0_make_matrix_Y__FPA4_fs((void*)(auStack_40), (int)((short)rot));
  ext_00103280((int)(void*)(auStack_40), (int)(void*)(auStack_40), (int)(pos));
  uVar1 = retail_add_tetra_model__16classADJ_SCR_MANFP14classWORK_COREP19ADJ_SCR_PRIM_HANDLEPA4_fPfPfii((void*)(self), (void*)(pParent), (void*)(pHandle), (void*)(auStack_40), (void*)(rad0), (void*)(rad1), (int)(type), (int)(no_bottom));
  return uVar1;

}
