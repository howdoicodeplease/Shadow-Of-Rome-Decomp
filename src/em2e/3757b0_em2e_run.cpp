// em2e_run  0x3757b0  (256 B)  from em2e.cpp
// Sets the run flag (m20 |= 0xa), then either terminates the spline when no
// target is set (frame_add_set(m21c, 0, 0); m739 = 1) or runs the two-stage
// turn state at m17.  Case 0 seeds m270 = 180 and pFree[0x31] = 6 and falls
// through into case 1, which drives em2e_run_sub(pEm, m514+0x90, 180.0f, 0);
// a completed turn under 121 frames sets m739 and returns, otherwise m270 is
// decremented (or m739 set at zero).
//
// The final if/else must use `return;` in both branches, not `break;`: the
// returns route through the shared epilogue and leave the `b`/store delay
// slots that pad the epilogue to 16 bytes.  The `break;` form lets MWCC fall
// through, shortening the function by 8 bytes and shifting every exit branch
// (11 words off).  frame_add_set is a member of classMOTION_SPLINE; m514 is a
// void* because it is also used as the followed object elsewhere.  Verified
// byte-exact.

class classMOTION_SPLINE {
public:
    void frame_add_set(int, unsigned int);
};

class classEMNPC_EX {
public:
    char pad17[0x17];
    unsigned char m17;
    char pad20[0x20 - 0x18];
    unsigned long m20;
    char pad21c[0x21c - 0x28];
    classMOTION_SPLINE *m21c;
    char pad270[0x270 - 0x220];
    short m270;
    char pad514[0x514 - 0x272];
    void *m514;
    char pad739[0x739 - 0x518];
    unsigned char m739;
    char pad9a0[0x9a0 - 0x73a];
    char m9a0[0x40];
};

int em2e_run_sub(classEMNPC_EX *, float *, float, unsigned char);

void em2e_run(classEMNPC_EX *pEm)
{
    char *pFree = (char *)pEm + 0x9a0;
    pEm->m20 |= 0xa;
    if (pEm->m514 == 0) {
        pEm->m21c->frame_add_set(0, 0);
        pEm->m739 = 1;
        return;
    }
    switch (pEm->m17) {
    case 0:
        pEm->m270 = 180;
        pFree[0x31] = 6;
        pEm->m17++;
    case 1:
        if (em2e_run_sub(pEm, (float *)((char *)pEm->m514 + 0x90),
                         180.0f, 0)) {
            if (pEm->m270 < 121) {
                pEm->m739 = 1;
                return;
            }
        }
        if (pEm->m270 != 0) {
            pEm->m270--;
            return;
        }
        else {
            pEm->m739 = 1;
            return;
        }
    }
}
