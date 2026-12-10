/* bzip2.cpp: byte-stream wrapper around a caller-supplied buffer. */

extern unsigned char *g_pBuffer_base __attribute__((section(".sdata")));
extern unsigned char *g_pBuffer __attribute__((section(".sdata")));

extern "C" int BS_open(unsigned char *p)
{
    g_pBuffer_base = p;
    g_pBuffer = p;
    return 0;
}
