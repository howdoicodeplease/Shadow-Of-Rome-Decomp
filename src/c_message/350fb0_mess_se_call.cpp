// mess_se_call  0x350fb0  (116 bytes)  from c_message.cpp
// mess_se_call.  Looks up a sound id in a 6-entry, 8-byte-stride enable table
// at 0x4a1960 and, when the entry is 1, plays it through se_call using the
// paired pointer table at 0x4a1f24 with all optional arguments zero.
//
// The result starts at 0 and the two checks form one `&&` chain, which is why
// retail sets v0=0 in the first branch's delay slot and funnels both failures
// to a single epilogue.

struct MESS_TBL1 {
    int m0;
    int m4;
};

struct MESS_TBL2 {
    int m0;
    int m4;
};

extern MESS_TBL1 DAT_004a1960[];
extern MESS_TBL2 DAT_004a1f24[];

extern "C" void se_call__FUiUiPfUiScUc(unsigned int, unsigned int, float *,
                                       unsigned int, signed char,
                                       unsigned char);

int mess_se_call(unsigned short id)
{
    int ret = 0;
    if (id < 6 && DAT_004a1960[id].m0 == 1) {
        se_call__FUiUiPfUiScUc(DAT_004a1f24[id].m0, 0xffff, 0, 0, 0, 0);
        ret = 1;
    }
    return ret;
}
