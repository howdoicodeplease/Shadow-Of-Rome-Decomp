#ifndef RECOVERED_C_MOTION_BASE_HOKAN_CPP
#define RECOVERED_C_MOTION_BASE_HOKAN_CPP

// Partial declaration: the recovered member functions only. The
// retail data members of classMOTION_BASE are not reconstructed here,
// because none of these functions touches one.
class classMOTION_BASE {
public:
    void hokan();
};

// Recovered from c_motion_base.cpp: hokan at 0x23af10, 8 bytes, linkage hokan__16classMOTION_BASEFv, return void.
//
// Retail code: jr ra; delay slot 00000000.
// The retail function produced no code beyond the return, so
// the body is recorded as empty.
// Class data members are deliberately not declared, because this
// function touches none of them.

void classMOTION_BASE::hokan()
{
}

#endif
