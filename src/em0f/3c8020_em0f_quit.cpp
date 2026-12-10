extern "C" void retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE(void*, void*);
extern unsigned char DAT_004c8a60;

struct EM_TAIL {
    unsigned char pad0[0x10];
    unsigned int field10;
    unsigned char pad1[8];
    unsigned int field1c;
};

class classEMNPC_CORE;
void em0f_quit(classEMNPC_CORE* pEm)
{
    EM_TAIL* tail = (EM_TAIL*)((char*)pEm + 0x9a0);
    if (*(char *)(((char*)pEm + 0x9c8)) != 0) {
        retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE((void*)(&DAT_004c8a60), (void*)(&tail->field10));
        retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE((void*)(&DAT_004c8a60), (void*)(&tail->field1c));
    }
    return;
}
