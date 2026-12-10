// search  0x158660  (112 B)  from c_mdr_man.cpp
// classMDR_MAN::search.  Walks the MDR_MAN_INFO list at mHead and returns the
// first node whose bytes +8/+9 match group/id and whose byte +10 matches the
// signed short `type`; a negative type is a wildcard.
//
// The condition must be written `pInfo->m10 == type || type < 0`: MWCC tests
// equality first and then uses the sign of type to accept the wildcard
// (`bgez`).  Reversing the operands puts the `bgez` first and changes four
// words.  Verified byte-exact.

struct MDR_MAN_INFO {
    MDR_MAN_INFO *mNext;
    char pad8[8 - 4];
    unsigned char m8;
    unsigned char m9;
    unsigned char m10;
};

class classMDR_MAN {
public:
    MDR_MAN_INFO *mHead;
    MDR_MAN_INFO *search(unsigned char group, unsigned char id, short type);
};

MDR_MAN_INFO *classMDR_MAN::search(unsigned char group,
                                   unsigned char id, short type)
{
    MDR_MAN_INFO *pInfo = mHead;
    while (pInfo != 0) {
        if (pInfo->m8 == group && pInfo->m9 == id
            && (pInfo->m10 == type || type < 0))
            return pInfo;
        pInfo = pInfo->mNext;
    }
    return 0;
}
