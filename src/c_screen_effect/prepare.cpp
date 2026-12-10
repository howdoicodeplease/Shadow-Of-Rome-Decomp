#ifndef RECOVERED_C_SCREEN_EFFECT_PREPARE_CPP
#define RECOVERED_C_SCREEN_EFFECT_PREPARE_CPP

// Partial declaration: the recovered member functions only. The
// retail data members of classSCREEN_EFFECT are not reconstructed here,
// because none of these functions touches one.
class classSCREEN_EFFECT {
public:
    void prepare();
};

// Recovered from c_screen_effect.cpp: prepare at 0x158f60, 8 bytes, linkage prepare__18classSCREEN_EFFECTFv, return void.
//
// Retail code: jr ra; delay slot 00000000.
// The retail function produced no code beyond the return, so
// the body is recorded as empty.
// Class data members are deliberately not declared, because this
// function touches none of them.

void classSCREEN_EFFECT::prepare()
{
}

#endif
