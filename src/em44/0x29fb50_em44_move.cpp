// Recovered from em44.cpp: em44_move at 0x29fb50, 192 bytes.
//
// Two gp-relative dispatch tables, eight bytes apart at 0x4b0e08/0x4b0e10,
// each indexed by `*(unsigned char *)(pEm + 0x16)`.  The first callee takes no
// explicit argument (a0 still holds pEm); the second receives pEm and so the
// first call frees s0, which the compiler fills with `move s0,a0` in the jalr
// delay slot.  The section attribute plus --gp is what makes MWCC emit
// `addiu v0,gp,-0x7c68` instead of a `lui` absolute address.
//
// The mode selector must be an `int` local: with `unsigned char` the constants
// materialise as `daddiu v1,zero,7`, while retail uses `addiu`/li.  Writing the
// comparisons negated (`!(dist <= 20.0f)`) is what produces retail's
// `c.le.s` + `bc1t` shape; the positive spelling emits `c.lt.s` + `bc1f`.

class classEMNPC_EX;

extern void (*em44_tbl0[])() __attribute__((section(".sdata")));
extern void (*em44_tbl1[])(classEMNPC_EX*) __attribute__((section(".sdata")));
extern "C" void ext_0014df40(void*, void*);

void em44_move(classEMNPC_EX* pEm)
{
    unsigned char* self = (unsigned char*)pEm;

    em44_tbl0[*(unsigned char*)(self + 0x16)]();
    em44_tbl1[*(unsigned char*)(self + 0x16)](pEm);
    ext_0014df40((void*)(self + 0x50), pEm);

    float dist = *(float*)(self + 0x248);
    int mode;
    if (!(dist <= 20.0f)) {
        mode = 7;
    } else if (!(dist <= 10.0f)) {
        mode = 6;
    } else {
        mode = 5;
    }
    *(unsigned char*)(self + 0x923) = mode;
    *(unsigned char*)(self + 0x943) = mode;
    *(unsigned char*)(self + 0x963) = mode;
    *(unsigned char*)(self + 0x983) = mode;
}
