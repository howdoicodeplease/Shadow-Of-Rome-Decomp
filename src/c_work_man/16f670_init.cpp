// classWORK_MAN::init  0x16f670  (164 bytes)  from c_work_man.cpp
// Two loops: the 16 list heads/tails are cleared as word pairs (the compiler
// unrolls eight per iteration), then the 16 64-byte flag blocks are memset.
// The second loop's pointer must start at `this` and be offset by 0x80 at the
// call, so the base stays in s0 and the counter in s1 as retail has them; a
// pointer already advanced by 0x80 makes MWCC fold the add into the setup and
// swaps the two saved registers.

extern "C" void *memset(void *, int, unsigned int);

class WORK_MAN_LIST;

class classWORK_MAN {
public:
    WORK_MAN_LIST *mpList_tag[16];
    WORK_MAN_LIST *mpList_last[16];
    char mList_flag[16][64];
    void init();
};

void classWORK_MAN::init()
{
    int i;
    for (i = 0; i < 16; i++) {
        mpList_last[i] = 0;
        mpList_tag[i] = 0;
    }
    int j;
    char *p = (char *)this;
    for (j = 0; j < 16; j++) {
        memset(p + 0x80, 0, 64);
        p += 64;
    }
}
