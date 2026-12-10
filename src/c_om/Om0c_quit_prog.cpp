extern "C" void retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE(void*, void*);
extern unsigned char DAT_004c8a60;

struct OM_TAIL {
    unsigned int unk0;
    unsigned int unk4;
    union { unsigned char flag8; unsigned int word8; };
    unsigned int unk12;
};

class classOM;
void Om0c_quit_prog(classOM* pOm)
{
    OM_TAIL* tail = (OM_TAIL*)((char*)pOm + 0x780);
    if ((tail->flag8 != 0) && (*(int *)(((char*)pOm + 0x76c)) != 0)) {
        retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE((void*)(&DAT_004c8a60), (void*)((void *)(*(int *)(((char*)pOm + 0x76c)) + 0xc)));
        tail->flag8 = 0;
    }
    return;
}
