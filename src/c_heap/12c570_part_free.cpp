extern "C" void retail_free__9classHEAPFPv(void*, void*);

class classHEAP {
public:
    void part_free(void* pWork, unsigned int size);
};

void classHEAP::part_free(void* pWork, unsigned int size)
{
    unsigned int* self = (unsigned int*)this;
    unsigned int* header = (unsigned int*)((char*)pWork - 0x20);

    int iVar1 = (int)header[4] - (size >> 4);
    if (iVar1 < 1) {
        retail_free__9classHEAPFPv((void*)(self), (void*)(pWork));
    }
    else {
        header[4] = iVar1;
        header[5] = header[5] + (size >> 4);
    }
    return;
}
