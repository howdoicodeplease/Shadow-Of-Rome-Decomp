// get_hit_work_adr  0x173230  (80 bytes)  from c_hit.cpp
// classHIT::get_hit_work_adr.  Returns the hit-work record for index `no`:
// the count at 0x0 must be greater than `no`, and the base at 0x4 and the count
// itself must be non-zero.  Records are 192 bytes (12 dwords * 16).
//
// The second guard must be the short-circuit `mNum == 0 || mBase == 0`; two
// separate `if (x == 0) return 0;` statements make MWCC invert the mNum test
// and split the shared return block.

class classHIT {
public:
    int mNum;
    int mBase;
    int get_hit_work_adr(int no);
};

int classHIT::get_hit_work_adr(int no)
{
    if (no >= mNum) {
        return 0;
    }
    if (mNum == 0 || mBase == 0) {
        return 0;
    }
    return mBase + no * 192;
}
