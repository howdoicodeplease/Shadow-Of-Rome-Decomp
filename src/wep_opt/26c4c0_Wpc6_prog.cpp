extern "C" void retail_set_parts_disp__10classMODELFP14classWORK_CORE(void*, void*);

class classWEAPON {
public:
    int pad0;
    unsigned char flag;
};

void Wpc6_prog(classWEAPON* pWep)
{
    int iVar1;
    iVar1 = *(int *)(((char*)pWep + 900));
    if ((*(char *)(((char*)pWep + 0x397)) == '\x02') && (iVar1 != 0)) {
        if (((*(unsigned long *)(iVar1 + 0x20) & 0x1000000000) == 0) || (*(char *)(iVar1 + 0x620) != ',')) {
            if (pWep->flag == '\x01') {
                pWep->flag = 0;
                retail_set_parts_disp__10classMODELFP14classWORK_CORE((void*)((void *)(((char*)pWep + 0x50))), (void*)(pWep));
            }
        }
        else if (pWep->flag == '\0') {
            pWep->flag = 1;
            retail_set_parts_disp__10classMODELFP14classWORK_CORE((void*)((void *)(((char*)pWep + 0x50))), (void*)(pWep));
        }
    }
    return;
}
