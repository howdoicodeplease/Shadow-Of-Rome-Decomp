// omaf_wait  0x3f4610  (136 bytes)  from c_om.cpp
// omaf_wait.  Counts the four set mask bits 148-151 in the global table at
// 0x551c00 (+0x630), then, when the counter byte at +0x781 is below that
// count, bumps it and sets the four wait bytes at +0x14..+0x17.
//
// The +0x780 base pointer is computed before the loop (retail keeps it in t3),
// and the loop index is unsigned so the bound test is `sltiu` like retail.

class classOM {
};

extern unsigned char DAT_00551c00[];

void omaf_wait(classOM *p)
{
    unsigned char *q = (unsigned char *)p + 0x780;
    unsigned int count = 0;
    unsigned int i;
    for (i = 0; i < 4; i++) {
        unsigned int bit = 148 + i;
        unsigned int word = *(unsigned int *)(DAT_00551c00 + 0x630
                                             + (bit >> 5) * 4);
        if ((word & (1 << (bit & 31))) != 0) {
            count++;
        }
    }
    unsigned char cur = q[1];
    if (cur < count) {
        q[1] = cur + 1;
        *(unsigned char *)((char *)p + 0x14) = 1;
        *(unsigned char *)((char *)p + 0x15) = 1;
        *(unsigned char *)((char *)p + 0x16) = 1;
        *(unsigned char *)((char *)p + 0x17) = 0;
    }
}
