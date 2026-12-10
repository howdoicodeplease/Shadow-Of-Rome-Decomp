#ifndef RECOVERED_C_AREA_VOICE_REQ_CPP
#define RECOVERED_C_AREA_VOICE_REQ_CPP

// Partial declaration: the recovered member functions only. The
// retail data members of classAREA are not reconstructed here,
// because none of these functions touches one.
class classAREA {
public:
    void voice_req(int);
};

// Recovered from c_area.cpp: voice_req at 0x1e6570, 8 bytes, linkage voice_req__9classAREAFi, return void.
//
// Retail code: jr ra; delay slot 00000000.
// The retail function produced no code beyond the return, so
// the body is recorded as empty.
// Class data members are deliberately not declared, because this
// function touches none of them.

void classAREA::voice_req(int)
{
}

#endif
