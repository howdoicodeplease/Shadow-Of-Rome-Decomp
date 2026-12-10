/* c_mimeseq.cpp: clear the two counters and the package count. */

extern unsigned int pl_info_num __attribute__((section(".sdata")));

extern "C" int init(int *self)
{
    self[0] = 0;
    self[1] = 0;
    pl_info_num = 0;
    return 0;
}
