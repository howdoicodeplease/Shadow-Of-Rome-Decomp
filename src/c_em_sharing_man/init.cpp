#ifndef RECOVERED_C_EM_SHARING_MAN_INIT_CPP
#define RECOVERED_C_EM_SHARING_MAN_INIT_CPP

// Partial declaration: the recovered member functions only. The
// retail data members of classEM_SHARING_MAN are not reconstructed here,
// because none of these functions touches one.
class classEM_SHARING_MAN {
public:
    void init();
};

// Recovered from c_em_sharing_man.cpp: init at 0x32fde0, 8 bytes, linkage init__19classEM_SHARING_MANFv, return void.
//
// Retail code: jr ra; delay slot 00000000.
// The retail function produced no code beyond the return, so
// the body is recorded as empty.
// Class data members are deliberately not declared, because this
// function touches none of them.

void classEM_SHARING_MAN::init()
{
}

#endif
