#ifndef RECOVERED_C_EVENT_INIT_CPP
#define RECOVERED_C_EVENT_INIT_CPP

// Partial declaration: the recovered member functions only. The
// retail data members of classEVENT are not reconstructed here,
// because none of these functions touches one.
class classEVENT {
public:
    void init();
};

// Recovered from c_event.cpp: init at 0x2abe20, 8 bytes, linkage init__10classEVENTFv, return void.
//
// Retail code: jr ra; delay slot 00000000.
// The retail function produced no code beyond the return, so
// the body is recorded as empty.
// Class data members are deliberately not declared, because this
// function touches none of them.

void classEVENT::init()
{
}

#endif
