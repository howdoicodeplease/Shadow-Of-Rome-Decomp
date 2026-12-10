// set_work_rgba  0x335350  (64 B)  from c_anm_spr.cpp
// classANM_SPR::set_work_rgba.  Validates work_no < 32 and the work slot's
// active byte, then stores the rgba word at slot+0x18.  Returns -1 on failure
// and 0 on success.
//
// The work array starts at this+0x82c with a **60-byte** stride (retail
// computes idx*15 then <<2); a 240-byte stride emits an sll by 4 and is one
// word off.  The shared result local `ret = -1` gives retail's common -1
// return without extra blocks.  Verified byte-exact.

struct ANM_WORK {
    unsigned char mActive;
    char pad[0x18 - 1];
    unsigned int mRgba;
    char pad2[0x3c - 0x1c];
};

class classANM_SPR {
public:
    char pad82c[0x82c];
    ANM_WORK mWork[32];
    int set_work_rgba(unsigned char work_no, unsigned int rgba);
};

int classANM_SPR::set_work_rgba(unsigned char work_no, unsigned int rgba)
{
    int ret = -1;
    if (work_no < 32) {
        if (mWork[work_no].mActive != 0) {
            mWork[work_no].mRgba = rgba;
            ret = 0;
        }
    }
    return ret;
}
