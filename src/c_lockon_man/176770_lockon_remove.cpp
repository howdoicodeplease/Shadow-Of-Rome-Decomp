// lockon_remove  0x176770  (104 bytes)  from c_lockon_man.cpp
// classLOCKON_MAN::lockon_remove.  Selects the bank opposite mBank, then scans
// that bank's 8-byte slot array for the given lock-on, clearing every match and
// returning how many were cleared.
//
// The count must be read as the array element directly (`mCounts[bank]`) rather
// than through a `signed char *pCount` local: the pointer local makes MWCC emit
// `addu a2,a2,a0`, while the member expression gives retail's `addu a2,a0,a2`.
// The count is reloaded every iteration because clearing a slot may alias it.

class classLOCKON {
};

class classLOCKON_MAN {
public:
    signed char mCounts[2];
    signed char mBank;

    int lockon_remove(classLOCKON *p);
};

int classLOCKON_MAN::lockon_remove(classLOCKON *p)
{
    int bank = (int)mBank ^ 1;
    char *pSlot = (char *)this + (bank << 9) + 8;
    int ret = 0;
    int i;
    for (i = 0; i < mCounts[bank]; i++) {
        if (*(classLOCKON **)pSlot == p) {
            *(classLOCKON **)pSlot = 0;
            ret++;
        }
        pSlot += 8;
    }
    return ret;
}
