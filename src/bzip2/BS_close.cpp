/* bzip2.cpp: number of bytes consumed since BS_open. */

extern unsigned char *g_pBuffer_base __attribute__((section(".sdata")));
extern unsigned char *g_pBuffer __attribute__((section(".sdata")));

extern "C" int BS_close(void)
{
    return g_pBuffer - g_pBuffer_base;
}
