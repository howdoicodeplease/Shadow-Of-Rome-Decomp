extern int DAT_004e6a10;

void ctrl02_kakashi_break()
{
    for (int* p = (int *)DAT_004e6a10; p != 0; p = (int *)*p) {
        unsigned char* q = *(unsigned char **)((char *)p + 4);
        if (q[2] == 2) {
            unsigned char* r = *(unsigned char **)(q + 0x3a4);
            if (*(int *)(r + 0x34) != 0) {
                r[0x5d] = r[0x5d] + 1;
            }
            *(int *)0x4be330 = r[0x5d];
            return;
        }
    }
}
