extern "C" void retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE(void*, void*);
extern unsigned char DAT_004c8a60;

struct OM_TAIL {
    unsigned int unk0;
    unsigned int unk4;
    unsigned int unk8;
    union { unsigned char flag12; unsigned int word12; };
};

class classOM;
void Om3d_quit_prog(classOM* pOm)
{
    OM_TAIL* tail = (OM_TAIL*)((char*)pOm + 0x780);
    if ((tail->flag12 != 0) && (*(void **)(((char*)pOm + 0x76c)) != (void *)0x0)) {
        retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE((void*)(&DAT_004c8a60), (void*)(*(void **)(((char*)pOm + 0x76c))));
        tail->flag12 = 0;
    }
    return;
}
