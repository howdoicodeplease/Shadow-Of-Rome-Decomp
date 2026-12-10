// mess_voice_call  0x3510a0  (116 bytes)  from mess_voice.cpp
// mess_voice_call.  The voice twin of mess_se_call: the enable table is the
// same 8-byte-stride array at 0x4a1960, but the id range is 184 and the
// playback id comes from the entry's +4 field (retail's base 0x4a1964 + id*8).
//
// Everything else follows mess_se_call: one `ret` local initialised to 0, an
// `&&` chain, and the shared epilogue.

struct MESS_TBL1 {
    int m0;
    int m4;
};

extern MESS_TBL1 DAT_004a1960[];

extern "C" void se_call__FUiUiPfUiScUc(unsigned int, unsigned int, float *,
                                       unsigned int, signed char,
                                       unsigned char);

int mess_voice_call(unsigned short id)
{
    int ret = 0;
    if (id < 184 && DAT_004a1960[id].m0 == 1) {
        se_call__FUiUiPfUiScUc(DAT_004a1960[id].m4, 0xffff, 0, 0, 0, 0);
        ret = 1;
    }
    return ret;
}
