// mess_check  0x1d7c80  (72 bytes)  from c_act_atr.cpp
// classACT_ATR::mess_check.  Returns the active message pointer: m4 normally,
// or m10 when bit 0 of the u16 at m4+4 is set; returns null when the pointer is
// null or its first byte is not 9.
//
// The pointer must be `unsigned char *`: with `char *` MWCC emits a signed `lb`
// for the `*pAp != 9` test instead of retail's `lbu`.

class classACT_ATR {
public:
    char pad0[4];
    int m4;
    char pad8[0x10 - 8];
    int m10;

    void *mess_check();
};

void *classACT_ATR::mess_check()
{
    unsigned char *pAp = (unsigned char *)m4;
    if (pAp != 0) {
        if ((*(unsigned short *)(pAp + 4) & 1) != 0) {
            pAp = (unsigned char *)m10;
        }
        if (pAp != 0 && *pAp != 9) {
            pAp = 0;
        }
    }
    return pAp;
}
