#ifndef RECOVERED_C_MESS_SEQ_SEQ_INIT_CPP
#define RECOVERED_C_MESS_SEQ_SEQ_INIT_CPP

#include "include/recovered_types.h"

// Recovered from c_mess_seq.cpp: seq_init at 0x308ad0, 32 bytes, linkage seq_init__13classMESS_SEQFv, return int.
//
// Retail code: 6 store(s) through the object or
// a derived base (sw 20; sw 16; sw 0; sw 4; sw 8; sw 12) ending in jr ra.
// Member names come from the DWARF record for classMESS_SEQ,
// resolved through its base-class chain.

int classMESS_SEQ::seq_init()
{
    mMess_cnt = 0;
    mMess_seq_old = 0;
    mpMess_seq[0] = (MESS_SEQ_HEAD*)(0);
    mpMess_seq[1] = (MESS_SEQ_HEAD*)(0);
    mpMess_seq[2] = (MESS_SEQ_HEAD*)(0);
    mpMess_seq[3] = (MESS_SEQ_HEAD*)(0);
    return 0;
}

#endif
