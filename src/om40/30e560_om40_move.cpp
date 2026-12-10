#include "include/recovered_types.h"

// om40_move  0x30e560  (160 bytes)  from om40.cpp
//
// Single-case switch on mRno2.  In state 0, if mCheck_kind_no bit 0 and
// mCheck_model_no bits 0-1 are both set, the mFree0 id marks a work bit in the
// global 0x5524c4 bitmap and the Rno state quad resets to (2, 0, 0, 0).  The
// frame timer at 0x270 always increments.
//
// The outer test must be a `switch` — an if produces the inverted bnez form
// and loses the eight-byte dispatch (beqz case0; b end).  `mFree0 & 0xff` is
// required: the plain byte load gives an arithmetic `sra` and drops the
// `andi 0xff`, changing the function size.

extern unsigned int DAT_005524c4[];

void om40_move(classOM *pOm)
{
    switch (pOm->mRno2) {
    case 0:
        if ((pOm->mCheck_kind_no & 1) == 0) {
            break;
        }
        if ((pOm->mCheck_model_no & 3) == 0) {
            break;
        }
        if (pOm->mFree0 != 0) {
            unsigned int id = pOm->mFree0 & 0xff;
            DAT_005524c4[id >> 5] |= 1 << (id & 0x1f);
        }
        pOm->mRno0 = 2;
        pOm->mRno1 = 0;
        pOm->mRno2 = 0;
        pOm->mRno3 = 0;
        break;
    }
    pOm->mTimer0 = pOm->mTimer0 + 1;
}
