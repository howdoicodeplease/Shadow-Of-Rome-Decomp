// remove  0x226980  (128 B)  from c_light.cpp
// classLIGHT::remove.  Clears the low 3-bit flag field of the work record, then
// swap-removes it from the pointer array at this+0xc04: find its index, decrement
// the count at this+0xc00, move the last pointer into the hole, and stop.
//
//   pWk->mFlag = 0;                 // 3-bit bitfield: lbu/and/or/sb
//   for (i = 0; i < mCount; i++)
//       if (mWork[i] == pWk) {
//           mWork[i] = mWork[--mCount];
//           break;
//       }
//
// The pre-decrement is essential: `--mCount` makes the index use the just-
// decremented value directly, while `mCount--; ... mWork[mCount]` reloads the
// count and is six words off.  A plain `mFlags &= 0xf8` is not the bitfield
// assignment and loses the `or zero` (32 words off).  Verified byte-exact.

struct LIGHT_WORK {
    unsigned char mFlag : 3;
    unsigned char mOther : 5;
    char pad[3];
};

class classLIGHT {
public:
    char padc00[0xc00];
    int mCount;
    LIGHT_WORK *mWork[64];
    void remove(LIGHT_WORK *pWk);
};

void classLIGHT::remove(LIGHT_WORK *pWk)
{
    pWk->mFlag = 0;
    unsigned int i;
    for (i = 0; i < mCount; i++) {
        if (mWork[i] == pWk) {
            mWork[i] = mWork[--mCount];
            break;
        }
    }
}
