// cup_view  0x3dc9e0  (184 bytes)  from c_result_task.cpp
// classRESULT_TASK::cup_view.  Three-state cup display: state 0 sets +0x12f and,
// when the global flag at 0x552656 is set, seeds +0xb8 to 512, ORs 4 into
// +0x12e and advances the state, otherwise bumps +2 and resets state 0;
// state 1 subtracts 8 from +0xb8 and clamps/advances at 257; state 2 bumps +2
// and resets state 0.
//
// The state-0 flag arm deliberately falls through into state 1 - there is no
// `break` on that path, only on the clear-flag path.  That fallthrough is what
// makes retail's `bnez flag -> seed block` layout (the clear path stays on the
// fallthrough) and lets the seed block run straight into the state-1 code.

class classRESULT_TASK {
public:
    char pad0[2];
    unsigned char m2;
    unsigned char m3;
    char pad1[0xb8 - 4];
    int mB8;
    char pad2[0x12e - 0xbc];
    unsigned char m12e;
    unsigned char m12f;

    void cup_view();
};

extern signed char DAT_00552656;

void classRESULT_TASK::cup_view()
{
    switch (m3) {
    case 0:
        m12f = 1;
        if (DAT_00552656 == 0) {
            m2 = m2 + 1;
            m3 = 0;
            break;
        }
        mB8 = 512;
        m12e |= 4;
        m3 = m3 + 1;
        /* fall through */
    case 1:
        mB8 = mB8 - 8;
        if (mB8 < 257) {
            mB8 = 256;
            m3 = m3 + 1;
        }
        break;
    case 2:
        m2 = m2 + 1;
        m3 = 0;
        break;
    }
}
