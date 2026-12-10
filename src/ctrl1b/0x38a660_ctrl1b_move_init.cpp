// Recovered from ctrl1b.cpp: ctrl1b_move_init at 0x38a660, 652 bytes.
//
// The dispatch table at 0x47def0 must be addressed as a symbol, not a numeric
// constant: `lui v0,0x48; addiu v0,v0,-8464` plus the base-first `addu` is what
// retail emits, while a literal produces `lui 0x47; ori 0xdef0` and the
// reversed addu.  Adding g_addr_47def0 as an array of function pointers and
// indexing it gives all three words back.

extern void (*g_addr_47def0[])();
extern unsigned char g_addr_47c800[];
extern unsigned char g_addr_47c870[];
extern unsigned char g_addr_53e354[];
extern unsigned char g_addr_53e358[];
extern unsigned char g_addr_53e35c[];
extern unsigned char g_addr_53e360[];
extern unsigned char g_addr_53e364[];
extern unsigned char g_addr_53e368[];
extern unsigned char g_addr_53e36c[];
extern unsigned char g_addr_53e370[];
extern "C" void* retail_Set_single_obj_package_effect__FP12EFC_SET_DATAP14classOBJ_MODELPfUcUcUi(void*, void*, void*, int, int, int);

class classCTRL;
void ctrl1b_move_init(classCTRL* pCtrl)
{

  *(unsigned int *)(((char*)pCtrl + 0x3c4)) = 0;
  *(unsigned char *)(((char*)pCtrl + 0x18)) = 0;
  *(unsigned char *)(((char*)pCtrl + 0x15)) = 1;
  *(unsigned char *)(((char*)pCtrl + 0x16)) = 0;
  *(unsigned char *)(((char*)pCtrl + 0x17)) = 0;
  g_addr_47def0[*(unsigned char *)(((char*)pCtrl + 0x15))]();
  retail_Set_single_obj_package_effect__FP12EFC_SET_DATAP14classOBJ_MODELPfUcUcUi((void*)((unsigned int*)(unsigned int*)g_addr_47c800), (void*)(*(void **)(void **)g_addr_53e354), (void*)0, (int)(0), (int)(1), (int)(2));
  retail_Set_single_obj_package_effect__FP12EFC_SET_DATAP14classOBJ_MODELPfUcUcUi((void*)((unsigned int*)(unsigned int*)g_addr_47c870), (void*)(*(void **)(void **)g_addr_53e354), (void*)0, (int)(0), (int)(1), (int)(2));
  retail_Set_single_obj_package_effect__FP12EFC_SET_DATAP14classOBJ_MODELPfUcUcUi((void*)((unsigned int*)(unsigned int*)g_addr_47c800), (void*)(*(void **)(void **)g_addr_53e358), (void*)0, (int)(0), (int)(1), (int)(2));
  retail_Set_single_obj_package_effect__FP12EFC_SET_DATAP14classOBJ_MODELPfUcUcUi((void*)((unsigned int*)(unsigned int*)g_addr_47c870), (void*)(*(void **)(void **)g_addr_53e358), (void*)0, (int)(0), (int)(1), (int)(2));
  retail_Set_single_obj_package_effect__FP12EFC_SET_DATAP14classOBJ_MODELPfUcUcUi((void*)((unsigned int*)(unsigned int*)g_addr_47c800), (void*)(*(void **)(void **)g_addr_53e35c), (void*)0, (int)(0), (int)(1), (int)(2));
  retail_Set_single_obj_package_effect__FP12EFC_SET_DATAP14classOBJ_MODELPfUcUcUi((void*)((unsigned int*)(unsigned int*)g_addr_47c870), (void*)(*(void **)(void **)g_addr_53e35c), (void*)0, (int)(0), (int)(1), (int)(2));
  retail_Set_single_obj_package_effect__FP12EFC_SET_DATAP14classOBJ_MODELPfUcUcUi((void*)((unsigned int*)(unsigned int*)g_addr_47c800), (void*)(*(void **)(void **)g_addr_53e360), (void*)0, (int)(0), (int)(1), (int)(2));
  retail_Set_single_obj_package_effect__FP12EFC_SET_DATAP14classOBJ_MODELPfUcUcUi((void*)((unsigned int*)(unsigned int*)g_addr_47c870), (void*)(*(void **)(void **)g_addr_53e360), (void*)0, (int)(0), (int)(1), (int)(2));
  retail_Set_single_obj_package_effect__FP12EFC_SET_DATAP14classOBJ_MODELPfUcUcUi((void*)((unsigned int*)(unsigned int*)g_addr_47c800), (void*)(*(void **)(void **)g_addr_53e364), (void*)0, (int)(0), (int)(1), (int)(2));
  retail_Set_single_obj_package_effect__FP12EFC_SET_DATAP14classOBJ_MODELPfUcUcUi((void*)((unsigned int*)(unsigned int*)g_addr_47c870), (void*)(*(void **)(void **)g_addr_53e364), (void*)0, (int)(0), (int)(1), (int)(2));
  retail_Set_single_obj_package_effect__FP12EFC_SET_DATAP14classOBJ_MODELPfUcUcUi((void*)((unsigned int*)(unsigned int*)g_addr_47c800), (void*)(*(void **)(void **)g_addr_53e368), (void*)0, (int)(0), (int)(1), (int)(2));
  retail_Set_single_obj_package_effect__FP12EFC_SET_DATAP14classOBJ_MODELPfUcUcUi((void*)((unsigned int*)(unsigned int*)g_addr_47c870), (void*)(*(void **)(void **)g_addr_53e368), (void*)0, (int)(0), (int)(1), (int)(2));
  retail_Set_single_obj_package_effect__FP12EFC_SET_DATAP14classOBJ_MODELPfUcUcUi((void*)((unsigned int*)(unsigned int*)g_addr_47c800), (void*)(*(void **)(void **)g_addr_53e36c), (void*)0, (int)(0), (int)(1), (int)(2));
  retail_Set_single_obj_package_effect__FP12EFC_SET_DATAP14classOBJ_MODELPfUcUcUi((void*)((unsigned int*)(unsigned int*)g_addr_47c870), (void*)(*(void **)(void **)g_addr_53e36c), (void*)0, (int)(0), (int)(1), (int)(2));
  retail_Set_single_obj_package_effect__FP12EFC_SET_DATAP14classOBJ_MODELPfUcUcUi((void*)((unsigned int*)(unsigned int*)g_addr_47c800), (void*)(*(void **)(void **)g_addr_53e370), (void*)0, (int)(0), (int)(1), (int)(2));
  retail_Set_single_obj_package_effect__FP12EFC_SET_DATAP14classOBJ_MODELPfUcUcUi((void*)((unsigned int*)(unsigned int*)g_addr_47c870), (void*)(*(void **)(void **)g_addr_53e370), (void*)0, (int)(0), (int)(1), (int)(2));
  return;

}
