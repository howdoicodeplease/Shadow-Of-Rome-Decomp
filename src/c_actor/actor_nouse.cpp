#ifndef RECOVERED_C_ACTOR_ACTOR_NOUSE_CPP
#define RECOVERED_C_ACTOR_ACTOR_NOUSE_CPP

// Partial declaration: the recovered member functions only. The
// retail data members of classACTOR are not reconstructed here,
// because none of these functions touches one.
class classACTOR {
public:
    void actor_nouse();
};

// Recovered from c_actor.cpp: actor_nouse at 0x2acf10, 8 bytes, linkage actor_nouse__10classACTORFv, return void.
//
// Retail code: jr ra; delay slot 00000000.
// The retail function produced no code beyond the return, so
// the body is recorded as empty.
// Class data members are deliberately not declared, because this
// function touches none of them.

void classACTOR::actor_nouse()
{
}

#endif
