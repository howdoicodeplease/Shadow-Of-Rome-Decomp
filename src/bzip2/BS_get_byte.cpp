/* bzip2.cpp: read one byte and advance the buffer cursor. */

extern unsigned char *g_pBuffer __attribute__((section(".sdata")));

extern "C" unsigned char BS_get_byte(void)
{
    return *g_pBuffer++;
}
