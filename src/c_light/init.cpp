#ifndef RECOVERED_C_LIGHT_INIT_CPP
#define RECOVERED_C_LIGHT_INIT_CPP

// Partial declaration: the recovered member functions only. The
// retail data members of classLIGHT are not reconstructed here,
// because none of these functions touches one.
class classLIGHT {
public:
    void init();
};

// Recovered from c_light.cpp: init at 0x226b10, 8 bytes, linkage init__10classLIGHTFv, return void.
//
// Retail code: jr ra; delay slot 00000000.
// The retail function produced no code beyond the return, so
// the body is recorded as empty.
// Class data members are deliberately not declared, because this
// function touches none of them.

void classLIGHT::init()
{
}

#endif
