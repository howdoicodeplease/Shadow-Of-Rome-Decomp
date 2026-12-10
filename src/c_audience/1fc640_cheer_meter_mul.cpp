// cheer_meter_mul  0x1fc640  (96 bytes)  from c_audience.cpp
// classAUDIENCE::cheer_meter_mul.  ORs the flag byte into the packed state byte
// at +0xc53, multiplies the integer meter at +0xc98 by the float argument
// (convert to float, multiply, convert back to int), clamps it to
// [0, mC9c] and returns the stored meter.
//
// The second bound must be written `mC9c < mC98` to get retail's
// `slt at,v0,v1` operand order.  Returning the member (rather than the
// clamped local) gives the `lw v0,0xc98(a0)` in the `jr` delay slot.

class classAUDIENCE {
public:
    char pad0[0xc53];
    unsigned char mC53;
    char pad1[0xc98 - 0xc54];
    int mC98;
    int mC9c;

    int cheer_meter_mul(int a1, float mul, unsigned char flags);
};

int classAUDIENCE::cheer_meter_mul(int a1, float mul, unsigned char flags)
{
    mC53 |= flags;
    mC98 = (int)((float)mC98 * mul);
    if (mC98 < 0) {
        mC98 = 0;
    }
    else if (mC9c < mC98) {
        mC98 = mC9c;
    }
    return mC98;
}
