extern "C" void retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE(void*, void*);
extern unsigned char DAT_004c8a60;

struct OM_TAIL {
    unsigned int unk0;
    unsigned int unk4;
    unsigned char flag8;
    unsigned char unk9;
    unsigned char unk10;
    unsigned char unk11;
    unsigned char flag12;
};

class classOM;
void om0e_die(classOM* pOm)
{
    OM_TAIL* tail = (OM_TAIL*)((char*)pOm + 0x780);
    if ((tail->flag8 != 0) && (*(int *)(((char*)pOm + 0x76c)) != 0)) {
        retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE((void*)(&DAT_004c8a60), (void*)((void *)(*(int *)(((char*)pOm + 0x76c)) + 0xc)));
        tail->flag8 = 0;
    }
    *(unsigned char *)(((char*)pOm + 0x14)) = 2;
    *(unsigned char *)(((char*)pOm + 0x15)) = 1;
    *(unsigned char *)(((char*)pOm + 0x16)) = 0;
    *(unsigned char *)(((char*)pOm + 0x17)) = 0;
    return;
}
