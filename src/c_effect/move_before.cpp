#ifndef RECOVERED_C_EFFECT_MOVE_BEFORE_CPP
#define RECOVERED_C_EFFECT_MOVE_BEFORE_CPP

// Partial declaration: the recovered member functions only. The
// retail data members of classEFC_SYS are not reconstructed here,
// because none of these functions touches one.
class classEFC_SYS {
public:
    void move_before();
};

// Recovered from c_effect.cpp: move_before at 0x18fc50, 8 bytes, linkage move_before__12classEFC_SYSFv, return void.
//
// Retail code: jr ra; delay slot 00000000.
// The retail function produced no code beyond the return, so
// the body is recorded as empty.
// Class data members are deliberately not declared, because this
// function touches none of them.

void classEFC_SYS::move_before()
{
}

#endif
