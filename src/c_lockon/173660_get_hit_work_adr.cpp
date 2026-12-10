// get_hit_work_adr  0x173660  (72 bytes)  from c_lockon.cpp
// classLOCKON::get_hit_work_adr.  Same shape as the classHIT version, but the
// count is a signed byte at 0x0 (so the test is `lb`, not `lw`, and the compare
// stays signed) and the records are 64 bytes.
//
// The `mNum == 0 || mBase == 0` short-circuit is required; separate ifs make
// MWCC invert the mNum test and lose the shared return block.

class classLOCKON {
public:
    signed char mNum;
    char pad[3];
    int mBase;
    int get_hit_work_adr(int no);
};

int classLOCKON::get_hit_work_adr(int no)
{
    if (no >= mNum) {
        return 0;
    }
    if (mNum == 0 || mBase == 0) {
        return 0;
    }
    return mBase + no * 64;
}
