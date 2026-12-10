#ifndef RECOVERED_C_PHYSICS_DRAW_CPP
#define RECOVERED_C_PHYSICS_DRAW_CPP

// Partial declaration: the recovered member functions only. The
// retail data members of classPHYSICS are not reconstructed here,
// because none of these functions touches one.
class classPHYSICS {
public:
    void draw();
};

// Recovered from c_physics.cpp: draw at 0x32c700, 8 bytes, linkage draw__12classPHYSICSFv, return void.
//
// Retail code: jr ra; delay slot 00000000.
// The retail function produced no code beyond the return, so
// the body is recorded as empty.
// Class data members are deliberately not declared, because this
// function touches none of them.

void classPHYSICS::draw()
{
}

#endif
