// Pl_lockon_param_set  0x159c70  (128 B)  from pl_common.cpp
//
// DWARF: int Pl_lockon_param_set(classPLAYER *pPl, int rno, int flag, int mode)
//   if (flag == 0) {
//       *(unsigned int *)&pPl->mRno0 = (rno << 8) + pPl->mRno0;
//       goto ret0;
//   }
//   if (mode == 0)
//       *(unsigned int *)&pPl->mRno0 = 0x04002700 + pPl->mRno0;
//   else
//       *(unsigned int *)&pPl->mRno0 = 0x04002800 + pPl->mRno0;
//   *(unsigned int *)&pPl->mRno0_rsv = (rno << 8) + pPl->mRno0;
//   return 1;
// ret0:
//   return 0;
//
// The 0x14 word store covers mRno0..mRno3; the 0x690 store covers the four
// mRno*_rsv bytes.  `goto ret0` is what keeps the zero return as a separate
// tail block instead of hoisting `move v0,zero` into the first branch delay
// slot.  The shift-first operand order gives retail's v0/v1 roles.
// Verified byte-exact.

class classPLAYER {
public:
    char pad0[0x14];
    unsigned char mRno0;
    unsigned char mRno1;
    unsigned char mRno2;
    unsigned char mRno3;
    char pad1[0x690 - 0x18];
    unsigned char mRno0_rsv;
};

extern "C" int Pl_lockon_param_set__FP11classPLAYERiii(
    classPLAYER *pPl, int rno, int flag, int mode)
{
    if (flag == 0) {
        *(unsigned int *)&pPl->mRno0 = (rno << 8) + pPl->mRno0;
        goto ret0;
    }
    if (mode == 0)
        *(unsigned int *)&pPl->mRno0 = 0x04002700 + pPl->mRno0;
    else
        *(unsigned int *)&pPl->mRno0 = 0x04002800 + pPl->mRno0;
    *(unsigned int *)&pPl->mRno0_rsv = (rno << 8) + pPl->mRno0;
    return 1;
ret0:
    return 0;
}
