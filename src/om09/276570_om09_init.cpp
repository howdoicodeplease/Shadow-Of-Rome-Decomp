extern "C" void* retail_group_set__12classTEX_FIXFP13MOD_GROUP_TBLP13MOD_GROUP_TBLi(void*, void*, void*, int);
extern "C" void* retail_init__12classTEX_FIXFP15classMODEL_BASEi(void*, void*, int);

struct OM09_TAIL {
    unsigned int unk0;
    unsigned int unk4;
    unsigned int unk8;
    unsigned short f0c;
    unsigned short f0e;
};

class classOM;
void om09_init(classOM* pOm)
{
    OM09_TAIL* tail = (OM09_TAIL*)((char*)pOm + 0x780);
    if (*(unsigned char *)(((char*)pOm + 0x18)) != 0) {
        retail_init__12classTEX_FIXFP15classMODEL_BASEi((void*)(tail), (void*)((void *)(((char*)pOm + 0x50))), (int)(1));
        retail_group_set__12classTEX_FIXFP13MOD_GROUP_TBLP13MOD_GROUP_TBLi((void*)(tail), (void*)(*(void **)(*(int *)(((char*)pOm + 200)) + 0x30)), (void*)0, (int)(-1));
        tail->f0c = 0;
        tail->f0e = 0;
    }
    *(unsigned char *)(((char*)pOm + 0x14)) = 1;
    *(unsigned char *)(((char*)pOm + 0x15)) = 1;
    *(unsigned char *)(((char*)pOm + 0x16)) = 0;
    *(unsigned char *)(((char*)pOm + 0x17)) = 0;
    return;
}
