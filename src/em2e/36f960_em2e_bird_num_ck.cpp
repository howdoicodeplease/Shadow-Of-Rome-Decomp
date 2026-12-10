// em2e_bird_num_ck  0x36f960  (172 B)  from em2e.cpp
// Counts how many of the bit slots selected by `type` are set in pEm->m19:
// type 0 -> bits 0..2, type 1 -> bits 3..3, type 2 -> bits 4..4.  Returns the
// count as a signed char.
//
// The shift result must be truncated back to unsigned char before the bit
// test: `((unsigned char)(pEm->m19 >> i)) & 1`.  Without the cast MWCC omits
// the redundant `andi 0xff` and the loop/back-edge shifts by two words
// (16 words off).  The switch case order 0,1,2 emits retail's 2/1/0 test
// cascade.  Verified byte-exact.

class classEMNPC_EX {
public:
    char pad19[0x19];
    unsigned char m19;
};

signed char em2e_bird_num_ck(classEMNPC_EX *pEm, unsigned char type)
{
    unsigned char i, i_st, i_end, entry_num;
    switch (type) {
    case 0: i_st = 0; i_end = 3; break;
    case 1: i_st = 3; i_end = 4; break;
    case 2: i_st = 4; i_end = 5; break;
    }
    entry_num = 0;
    for (i = i_st; i < i_end; i++) {
        if (((unsigned char)(pEm->m19 >> i)) & 1)
            entry_num++;
    }
    return (signed char)entry_num;
}
