#ifndef RECOVERED_C_MOTION_BASE_SET_23AF40_CPP
#define RECOVERED_C_MOTION_BASE_SET_23AF40_CPP

// Partial declaration: the recovered member functions only. The
// retail data members of classMOTION_BASE are not reconstructed here,
// because none of these functions touches one.
class classMOTION_BASE {
public:
    unsigned int set(unsigned int, unsigned int);
};

// Recovered from c_motion_base.cpp: set at 0x23af40, 8 bytes, linkage set__16classMOTION_BASEFUiUi, return unsigned int.
//
// Retail code: jr ra; delay slot 0000102d.
// The body is INFERRED from that delay slot, not recovered from
// source: the retail statement may have been an expression that
// constant-folded.
// Class data members are deliberately not declared, because this
// function touches none of them.

unsigned int classMOTION_BASE::set(unsigned int, unsigned int)
{
    return 0;
}

#endif
