// Recovered from pl_common.cpp: Pl_check_guard at 0x1686e0, 256 bytes.
// Guard check dispatcher: each sub-check is called with a second argument of 0 and the result is bool-normalized with sltu.

#ifndef RECOVERED_PL_CHECK_GUARD_CPP
#define RECOVERED_PL_CHECK_GUARD_CPP

// Pl_attack_ck  0x15e5f0  (252 B)  from pl_common.cpp
//
// DWARF: unsigned int Pl_attack_ck(classPLAYER *pPl, unsigned int type)
//   switch (pPl->mId) {
//   case 0,1,2,4,5,6:  ret = Pl00_attack_ck(pPl, type); break;
//   case 3,10:         ret = Pl03_attack_ck(pPl, type); break;
//   case 16..23:       ret = Pl10_attack_ck(pPl, type); break;
//   default:           ret = 0; break;
//   }
//   return ret;
//
// `ret` must be UNINITIALIZED and the zero must live in `default:`; initialising
// `ret = 0` at the top moves the dispatch and costs 16 bytes.  The case groups
// are listed low-to-high (0-6, 3/10, 16-23) so MWCC's reverse-label emission
// produces retail's 23..16, 10/3, 6..0 chain, with the three call bodies in the
// same low-to-high order.  Verified byte-exact.

class classPLAYER {
public:
    char pad0[2];
    unsigned char mId;
};

extern "C" unsigned int Pl00_attack_ck__FP11classPLAYERUi(classPLAYER *, unsigned int);
extern "C" unsigned int Pl03_attack_ck__FP11classPLAYERUi(classPLAYER *, unsigned int);
extern "C" unsigned int Pl10_attack_ck__FP11classPLAYERUi(classPLAYER *, unsigned int);

extern "C" unsigned int Pl_check_guard__FP11classPLAYER(
    classPLAYER *pPl)
{
    unsigned int ret;
    switch (pPl->mId) {
    case 0:
    case 1:
    case 2:
    case 4:
    case 5:
    case 6:
        ret = Pl00_attack_ck__FP11classPLAYERUi(pPl, 0);
        break;
    case 3:
    case 10:
        ret = Pl03_attack_ck__FP11classPLAYERUi(pPl, 0);
        break;
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
        ret = Pl10_attack_ck__FP11classPLAYERUi(pPl, 0);
        break;
    default:
        ret = 0;
        break;
    }
    return ret != 0;
}

#endif
