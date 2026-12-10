// Set_chain_efc  0x1cdf60  (172 B)  from efc_chain.cpp
// get_sndatr_id(&DAT_004b1f54, buf, pos, 5.0f); if buf[0] is 5/6 call
// Set_tbl_efc_pos(12,2/3,0x8000,pos), else (12,0/1,0x8000,pos); return 2.
// The .sdata gp idiom and a 16-byte buffer (sp+0x20) are required.
// Verified byte-exact.

extern unsigned int DAT_004b1f54 __attribute__((section(".sdata")));
extern "C" void get_sndatr_id__12classSND_ATRFPA4_UcPff(
    void *, unsigned char (*)[4], float *, float);
extern "C" void Set_tbl_efc_pos__FUsUsUiPf(unsigned short, unsigned short,
                                           unsigned int, float *);

int Set_chain_efc(float *pos)
{
    unsigned char buf[16];
    get_sndatr_id__12classSND_ATRFPA4_UcPff(&DAT_004b1f54,
                                            (unsigned char (*)[4])buf, pos, 5.0f);
    if (buf[0] == 5 || buf[0] == 6) {
        Set_tbl_efc_pos__FUsUsUiPf(12, 2, 0x8000, pos);
        Set_tbl_efc_pos__FUsUsUiPf(12, 3, 0x8000, pos);
    } else {
        Set_tbl_efc_pos__FUsUsUiPf(12, 0, 0x8000, pos);
        Set_tbl_efc_pos__FUsUsUiPf(12, 1, 0x8000, pos);
    }
    return 2;
}
