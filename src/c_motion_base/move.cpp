#ifndef RECOVERED_C_MOTION_BASE_MOVE_CPP
#define RECOVERED_C_MOTION_BASE_MOVE_CPP

// Partial declaration: the recovered member functions only. The
// retail data members of classMOTION_BASE are not reconstructed here,
// because none of these functions touches one.
class classMOTION_BASE {
public:
    unsigned int move(float*);
};

// Recovered from c_motion_base.cpp: move at 0x23af20, 8 bytes, linkage move__16classMOTION_BASEFPf, return unsigned int.
//
// Retail code: jr ra; delay slot 24020001.
// The body is INFERRED from that delay slot, not recovered from
// source: the retail statement may have been an expression that
// constant-folded.
// Class data members are deliberately not declared, because this
// function touches none of them.

unsigned int classMOTION_BASE::move(float*)
{
    return 1;
}

#endif
