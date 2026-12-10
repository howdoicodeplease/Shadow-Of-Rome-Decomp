extern "C" void retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE(void*, void*);
extern "C" void retail_free__12classADJ_OBJFv(void*);
extern unsigned char DAT_004c8a60;
extern unsigned char DAT_004c8ad0;

struct OM_TAIL2 {
    unsigned char pad[0x10];
    int* field10;
    int* field14;
};

class classOM;
void Om02_quit_prog(classOM* pOm)
{
    OM_TAIL2* tail = (OM_TAIL2*)((char*)pOm + 0x780);
    int *piVar1;

    retail_free__12classADJ_OBJFv((void*)((void *)(((char*)pOm + 0x280))));
    piVar1 = tail->field10;
    if ((piVar1 != (int *)0x0) && (*piVar1 != 0)) {
        retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE((void*)(&DAT_004c8a60), (void*)(piVar1));
    }
    piVar1 = tail->field14;
    if ((piVar1 != (int *)0x0) && (*piVar1 != 0)) {
        retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE((void*)(&DAT_004c8ad0), (void*)(piVar1));
    }
    return;
}
