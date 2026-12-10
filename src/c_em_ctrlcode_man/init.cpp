#ifndef RECOVERED_C_EM_CTRLCODE_MAN_INIT_CPP
#define RECOVERED_C_EM_CTRLCODE_MAN_INIT_CPP

// Partial declaration: the recovered member functions only. The
// retail data members of classEM_CTRLCODE_MAN are not reconstructed here,
// because none of these functions touches one.
class classEM_CTRLCODE_MAN {
public:
    void init();
};

// Recovered from c_em_ctrlcode_man.cpp: init at 0x26b490, 8 bytes, linkage init__20classEM_CTRLCODE_MANFv, return void.
//
// Retail code: jr ra; delay slot 00000000.
// The retail function produced no code beyond the return, so
// the body is recorded as empty.
// Class data members are deliberately not declared, because this
// function touches none of them.

void classEM_CTRLCODE_MAN::init()
{
}

#endif
