// Efc21  0x38d5f0  (128 bytes)  from c_efc21.cpp
// Efc21.  Runs one step of the EFC21 state machine: while the mode byte at +3
// is 0, force the state byte at +0x2c from 0 to 1 (state 1 and 2 fall through,
// any other state skips the step), add the delta at +0x94 to the counter at
// +0x90, flag state 2 when the countdown at +0x98 post-decrements from zero,
// then publish counter >> 16 to the short at +0x24.
//
// The mode guard is a single-case switch so the body becomes the branch target
// (`beqz mode, body; b end`), and the `state == 0` set is another single-case
// switch so its store block lands after the `b tail` exactly as retail does.
// The countdown must be tested as a post-decrement (`(*m98)-- == 0`): the
// store then lands in the branch delay slot and m98 is never reloaded.
// The counter is unsigned, which is what makes the final shift `srl`.

class classEFFECT {
};

void Efc21(classEFFECT *p)
{
    unsigned char *q = (unsigned char *)p;
    switch (q[3]) {
    case 0:
        {
            unsigned char *s = q + 0x2c;
            if (*s == 1) {
                goto advance;
            }
            switch (*s) {
            case 0:
                *s = 1;
                break;
            default:
                goto tail;
            }
        advance:
            *(unsigned int *)(q + 0x90) += *(unsigned int *)(q + 0x94);
            if ((*(int *)(q + 0x98))-- == 0) {
                *s = 2;
            }
        tail:
            *(short *)(q + 0x24) =
                (unsigned short)(*(unsigned int *)(q + 0x90) >> 16);
        }
        break;
    }
}
