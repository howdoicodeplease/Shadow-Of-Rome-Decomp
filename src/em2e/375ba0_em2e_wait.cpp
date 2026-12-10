// em2e_wait  0x375ba0  (1016 B)  from em2e.cpp
// Enemy wait-state machine.  Case 0 starts a motion (com_wep_ex_motion_set)
// and keys the next action off m16: m16 == 0 seeds m270/m272, m17 = 10 and
// picks 14/15 from the 0x4ec270 LCG; m16 == 7 seeds mot_no = 15 and m17 = 20.
// Case 10 counts m272 down, then aims at m514: atan2f of the +0x90/+0x98
// deltas scaled by 651.8986 (4096 units per turn), Dir_ck(mB2, dir, 200),
// and action 0xa07/0xa08 for a positive/negative result, or m272 = 5.
// The common tail sets bit 0 of m20, calls the spline virtual at vtable+12,
// and either plays a random 0xa0e/0xa0f action or decrements m270.  Case 11
// sets bit 1 of m20 and frame_add_set on a successful virtual test.  Case 20
// calls em_com_attack_horming(pEm, m514, 64), plays 0xa0f on success, or
// counts m270 down and sets bit 1 of m20.
//
// Load-bearing source shapes:
//  - the m272 test is inverted: `if (m272 == 0) { large } else { m272--; }`.
//    The positive form puts the countdown inline and is 16 instructions off.
//  - Dir_ck's arguments are (pEm->mB2, dir, 200); the natural (dir, mB2)
//    order swaps a0/a1 and is 2 words off.
//  - the case-10 tail and case-11 use early returns, so each exit gets its
//    own `b epilogue` with the store in the delay slot.  A single trailing
//    return merges them into a shared branch (4 words off).
//  - case 20 returns after the 0xa0f action, then handles m270, then falls
//    through to `m20 |= 2`; keeping the bit set inside the timer branch
//    moves the whole block (10 words off).
//  - case 7's store order must be pFree[0x31], m270, m17, mot_no.  The
//    scheduler hoists the constant between the pFree store and m270, which
//    is the only order that reproduces c98-ca8.
//  - the LCG is the shared 0x4ec270 sequence; `rng % 3 != 0` selects 14 and
//    the zero case selects 15.
// MWCC's vtable has an 8-byte header, so vtable+12/+16 are virtual methods
// 1 and 2 (f1(int) and f2(int,int)).  atan2f is the 0x11f840 thunk to
// 0x11bcd0.  Verified byte-exact.

class classCHARACTER {
public:
    void com_wep_ex_motion_set(int, int);
};

class classMOTION_SPLINE {
public:
    virtual void f0();
    virtual int f1(int);
    virtual void f2(int, int);
    void frame_add_set(int, unsigned int);
};

class classEMNPC_EX {
public:
    char pad16[0x16];
    unsigned char m16;
    unsigned char m17;
    char pad20[0x20 - 0x18];
    unsigned long m20;
    char padb2[0xb2 - 0x28];
    short mB2;
    char pad21c[0x21c - 0xb4];
    classMOTION_SPLINE *m21c;
    char pad270[0x270 - 0x220];
    short m270;
    short m272;
    char pad514[0x514 - 0x274];
    void *m514;
    char pad739[0x739 - 0x518];
    unsigned char m739;
    char pad9a0[0x9a0 - 0x73a];
    char m9a0[0x40];
};

extern "C" float atan2f(float, float);
extern "C" void em_com_attack_horming(void *, void *, int);
short Dir_ck(short, short, short);

void em2e_wait(classEMNPC_EX *pEm)
{
    char *pFree = (char *)pEm + 0x9a0;
    short dir;
    short result;
    unsigned int mot_no;
    switch (pEm->m17) {
    case 0:
        ((classCHARACTER *)pEm)->com_wep_ex_motion_set(4, 111);
        switch (pEm->m16) {
        case 0:
            pFree[0x31] = 7;
            pEm->m270 = 30;
            pEm->m272 = 5;
            pEm->m17 = 10;
            {
                unsigned int rng = *(unsigned int *)0x4ec270;
                rng = ((rng << 1) + (rng >> 31) + 1) ^ 0x873ca9e5u;
                *(unsigned int *)0x4ec270 = rng;
                if (rng % 3 != 0)
                    mot_no = 14;
                else
                    mot_no = 15;
            }
            break;
        case 7:
            pFree[0x31] = 6;
            pEm->m270 = 30;
            pEm->m17 = 20;
            mot_no = 15;
            break;
        }
        pEm->m21c->f2(mot_no | 0xa00, 80);
        pEm->m20 |= 1;
        return;
    case 10:
        if (pEm->m272 == 0) {
            if (pEm->m514 != 0) {
                float dx = *(float *)((char *)pEm->m514 + 0x90)
                         - *(float *)((char *)pEm + 0x90);
                float dz = *(float *)((char *)pEm->m514 + 0x98)
                         - *(float *)((char *)pEm + 0x98);
                dir = (short)(atan2f(dx, dz) * 651.8986f);
                result = Dir_ck(pEm->mB2, dir, 200);
            }
            else {
                result = 0;
            }
            if (result > 0) {
                pFree[0x31] = 6;
                pEm->m21c->f2(0xa07, 64);
                pEm->m17++;
                return;
            }
            else if (result < 0) {
                pFree[0x31] = 6;
                pEm->m21c->f2(0xa08, 64);
                pEm->m17++;
                return;
            }
            else {
                pEm->m272 = 5;
            }
        }
        else {
            pEm->m272--;
        }
        pEm->m20 |= 1;
        if (pEm->m21c->f1(0)) {
            unsigned int rng = *(unsigned int *)0x4ec270;
            rng = ((rng << 1) + (rng >> 31) + 1) ^ 0x873ca9e5u;
            *(unsigned int *)0x4ec270 = rng;
            if (rng % 3 != 0)
                pEm->m21c->f2(0xa0e, 80);
            else
                pEm->m21c->f2(0xa0f, 80);
            return;
        }
        if (pEm->m270 != 0) {
            pEm->m270--;
            return;
        }
        pEm->m739 = 1;
        return;
    case 11:
        pEm->m20 |= 2;
        if (pEm->m21c->f1(0) == 0)
            return;
        pEm->m21c->frame_add_set(0, 0);
        pEm->m739 = 1;
        return;
    case 20:
        em_com_attack_horming(pEm, pEm->m514, 64);
        if (pEm->m21c->f1(0)) {
            pEm->m21c->f2(0xa0f, 80);
            return;
        }
        if (pEm->m270 != 0) {
            pEm->m270--;
        }
        else {
            pEm->m739 = 1;
            return;
        }
        pEm->m20 |= 2;
    }
}
