// param_clear  0x173130  (144 bytes)  from c_hit.cpp
// classHIT::param_clear.  Clears the per-hit fields of the 192-byte work record
// selected by id (0x66, 0x6a, 0x6e, the 64-bit word at 0x78, 0x81, 0x84, 0x87,
// 0x8e, 0x88, 0xa0, 0xa4, 0xaa and the 64-bit word at 0xb8), doing nothing when
// the record lookup fails.
//
// The lookup is `get_hit_work_adr(id)`, declared inline in the class so MWCC
// folds it into the caller — that fold produces retail's exact funnel (each
// `return 0` becomes `p = 0; goto join`, and the successful path falls into the
// join).  Writing the guards out in param_clear instead makes MWCC invert the
// first test and lose the shared join (24-35 words off).

struct HIT_WORK {
    char pad[0x100];
};

class classHIT {
public:
    int mNum;
    int mBase;

    inline HIT_WORK *get_hit_work_adr(int id);
    void param_clear(int id);
};

inline HIT_WORK *classHIT::get_hit_work_adr(int id)
{
    if (id >= mNum) {
        return 0;
    }
    if (mNum == 0 || mBase == 0) {
        return 0;
    }
    return (HIT_WORK *)(mBase + id * 192);
}

void classHIT::param_clear(int id)
{
    HIT_WORK *p = get_hit_work_adr(id);
    if (p != 0) {
        *(unsigned short *)((char *)p + 0x66) = 0;
        *(unsigned short *)((char *)p + 0x6a) = 0;
        *(unsigned short *)((char *)p + 0x6e) = 0;
        *(unsigned long *)((char *)p + 0x78) = 0;
        *(unsigned char *)((char *)p + 0x81) = 0;
        *(unsigned short *)((char *)p + 0x84) = 0;
        *(unsigned char *)((char *)p + 0x87) = 0;
        *(unsigned short *)((char *)p + 0x8e) = 0;
        *(unsigned int *)((char *)p + 0x88) = 0;
        *(unsigned int *)((char *)p + 0xa0) = 0;
        *(unsigned int *)((char *)p + 0xa4) = 0;
        *(unsigned short *)((char *)p + 0xaa) = 0;
        *(unsigned long *)((char *)p + 0xb8) = 0;
    }
}
