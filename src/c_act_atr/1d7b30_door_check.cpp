// door_check  0x1d7b30  (96 bytes)  from c_act_atr.cpp
// classACT_ATR::door_check.  Resolves the active message pointer (m4, or m10
// when bit 0 of the u16 at m4+4 is set) and accepts it only when its first byte
// is 3 and its second byte is below 8.
//
// The bound test must be written `pAp[1] > 7`: `>= 8` makes MWCC emit
// `slti v1,v1,8` and reuse the value register, while `> 7` gives retail's
// `slti at,v1,8`/`bnez at`.

class classACT_ATR {
public:
    char pad0[4];
    int m4;
    char pad8[0x10 - 8];
    int m10;

    void *door_check();
};

void *classACT_ATR::door_check()
{
    unsigned char *pAp = (unsigned char *)m4;
    if (pAp != 0) {
        if ((*(unsigned short *)(pAp + 4) & 1) != 0) {
            pAp = (unsigned char *)m10;
        }
        if (pAp != 0) {
            if (*pAp != 3) {
                pAp = 0;
            }
            else if (pAp[1] > 7) {
                pAp = 0;
            }
        }
    }
    return pAp;
}
