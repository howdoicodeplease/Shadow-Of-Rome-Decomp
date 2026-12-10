// classWORLD_UNIT_MAN::init  0x288a00  (164 bytes)  from c_world_unit_man.cpp
// Byte-identical twin of classWORK_MAN::init (0x16f670): the 16 list
// heads/tails cleared as word pairs (eight per unrolled iteration), then the
// 16 64-byte flag blocks memset through a pointer that starts at `this` and is
// offset by 0x80 at the call.

extern "C" void *memset(void *, int, unsigned int);

class WORK_MAN_LIST;

class classWORLD_UNIT_MAN {
public:
    WORK_MAN_LIST *mpList_tag[16];
    WORK_MAN_LIST *mpList_last[16];
    char mList_flag[16][64];
    void init();
};

void classWORLD_UNIT_MAN::init()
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
