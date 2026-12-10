extern "C" void retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE(void*, void*);
extern unsigned char DAT_004c8ad0;

class classOM;
void om9d_die(classOM* pOm)
{
    unsigned int* base = (unsigned int*)((char*)pOm + 0x780);
    if (base[4] != 0) {
        retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE((void*)(&DAT_004c8ad0), (void*)(*(void **)(((char*)pOm + 0x76c))));
        base[4] = 0;
    }
    *(unsigned char *)(((char*)pOm + 0x14)) = 2;
    *(unsigned char *)(((char*)pOm + 0x15)) = 1;
    *(unsigned char *)(((char*)pOm + 0x16)) = 0;
    *(unsigned char *)(((char*)pOm + 0x17)) = 0;
    return;
}
