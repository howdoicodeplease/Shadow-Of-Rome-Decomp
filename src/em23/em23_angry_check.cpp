extern int DAT_004e69e8;
extern unsigned char* DAT_004b1fe4 __attribute__((section(".sdata")));

unsigned char em23_angry_check()
{
    for (int* p = (int *)DAT_004e69e8; p != 0; p = (int *)*p) {
        unsigned char* q = *(unsigned char **)((char *)p + 4);
        if (q[2] == 35) {
            DAT_004b1fe4 = q + 0x9a0;
            return DAT_004b1fe4[0x24];
        }
    }
    return 0;
}
