// Set_maul_efc  0x1ce010  (204 B)  from efc_set.cpp
// get_sndatr_id(&DAT_004b1f54, buf, pos, 5.0f); if buf[0] is 5/6, query
// Effect_get_water_height(pos,&f) and store f into pos[1], then apply colors
// 2/3; otherwise apply 0/1.  Always returns 2.  A 12-byte buffer puts the
// float at sp+0x2c and reproduces retail stack offsets.  Verified byte-exact.

extern unsigned int DAT_004b1f54 __attribute__((section(".sdata")));
extern "C" void get_sndatr_id__12classSND_ATRFPA4_UcPff(
    void *, unsigned char (*)[4], float *, float);
extern "C" int Effect_get_water_height__FPfPf(float *, float *);
extern "C" void Set_tbl_efc_pos__FUsUsUiPf(unsigned short, unsigned short,
                                           unsigned int, float *);

int Set_maul_efc(float *pos)
{
    unsigned char buf[12];
    get_sndatr_id__12classSND_ATRFPA4_UcPff(&DAT_004b1f54,
                                            (unsigned char (*)[4])buf, pos, 5.0f);
    if (buf[0] == 5 || buf[0] == 6) {
        float f;
        if (Effect_get_water_height__FPfPf(pos, &f))
            pos[1] = f;
        Set_tbl_efc_pos__FUsUsUiPf(6, 2, 0x8000, pos);
        Set_tbl_efc_pos__FUsUsUiPf(6, 3, 0x8000, pos);
    } else {
        Set_tbl_efc_pos__FUsUsUiPf(6, 0, 0x8000, pos);
        Set_tbl_efc_pos__FUsUsUiPf(6, 1, 0x8000, pos);
    }
    return 2;
}
