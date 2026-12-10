extern "C" void retail_free__9classHEAPFPv(void*, void*);
extern unsigned char DAT_004ec4bc;

void CPK_free(void* unused, void* p)
{
    if (p != 0) {
        retail_free__9classHEAPFPv((void*)(&DAT_004ec4bc), p);
    }
}
