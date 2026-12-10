extern "C" void retail_scissor_auto__14classMODEL_SCRFv(void*);
extern "C" void retail_scissor_on__14classMODEL_SCRFv(void*);
extern unsigned char DAT_004c45d0;
extern unsigned char DAT_004c67f0;

class classEVENT {
public:
    int ev_scissor_set();
};

int classEVENT::ev_scissor_set()
{
    unsigned int* self = (unsigned int*)this;

    unsigned char cVar1;
    unsigned char *pcVar2;

    *(int *)(((char*)self + 0x2b0)) = *(int *)(((char*)self + 0x2b0)) + 1;
    pcVar2 = *(unsigned char **)(((char*)self + 0x2b0));
    *(unsigned char **)(((char*)self + 0x2b0)) = pcVar2 + 1;
    cVar1 = *pcVar2;
    if (cVar1 != 0) {
        retail_scissor_on__14classMODEL_SCRFv((void*)(&DAT_004c45d0));
        retail_scissor_on__14classMODEL_SCRFv((void*)(&DAT_004c67f0));
    }
    else {
        retail_scissor_auto__14classMODEL_SCRFv((void*)(&DAT_004c45d0));
        retail_scissor_auto__14classMODEL_SCRFv((void*)(&DAT_004c67f0));
    }
    *(unsigned char *)(((char*)self + 0x3b6)) = cVar1;
    *(unsigned char *)(((char*)self + 0x3b7)) = cVar1;
    return 1;
}
