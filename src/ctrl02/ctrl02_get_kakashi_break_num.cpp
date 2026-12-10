extern int DAT_004e6a10;

unsigned char ctrl02_get_kakashi_break_num()
{
    for (int* p = (int *)DAT_004e6a10; p != 0; p = (int *)*p) {
        unsigned char* q = *(unsigned char **)((char *)p + 4);
        if (q[2] == 2) {
            return *(unsigned char *)(*(int *)(q + 0x3a4) + 0x5d);
        }
    }
    return 0;
}
