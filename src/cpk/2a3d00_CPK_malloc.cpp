extern "C" void* retail_malloc__9classHEAPFUii(void*, unsigned int, int);
extern unsigned char DAT_004ec4bc;

void* CPK_malloc(void* unused, int a, int b)
{
    return retail_malloc__9classHEAPFUii((void*)(&DAT_004ec4bc), a * b, 16);
}
