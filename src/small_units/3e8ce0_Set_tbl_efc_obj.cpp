// Set_tbl_efc_obj  0x3e8ce0  (184 B)  from efc_table.cpp
// same table dispatch, calling Set_single_obj_package_effect(data,obj,pos,d,e,c).  Kind 0x02000000 entries are skipped when 0x551403 bit 0 is set.
// Assignment-in-condition is required for retail branch-delay scheduling.
// Verified byte-exact.

extern unsigned char DAT_004935c0;
extern unsigned char DAT_00551403;
class classOBJ_MODEL;
extern "C" void *Set_single_package_effect_pos__FP12EFC_SET_DATAUiPf(
    void *, unsigned int, float *);
extern "C" void *Set_single_package_effect__FP12EFC_SET_DATAUi(void *, unsigned int);
extern "C" void *Set_single_obj_package_effect__FP12EFC_SET_DATAP14classOBJ_MODELPfUcUcUi(
    void *, classOBJ_MODEL *, float *, unsigned char, unsigned char, unsigned int);
extern "C" void set_color__FP13EFC_TBL_PARAMP11classEFFECTUs(void *, void *, unsigned short);

void *Set_tbl_efc_obj(unsigned short a, unsigned short b, classOBJ_MODEL *obj,
                      float *pos, unsigned char d, unsigned char e2, unsigned int c)
{
    void *e = (void *)((char *)&DAT_004935c0 + (a & 0xffff) * 8);
    void *data = *(void **)((char *)*(void **)e + (b & 0xffff) * 4);
    if (*(unsigned int *)((char *)e + 4) == 0x02000000 && (DAT_00551403 & 1) != 0)
        return 0;
    void *r;
    if ((r = Set_single_obj_package_effect__FP12EFC_SET_DATAP14classOBJ_MODELPfUcUcUi(
             data, obj, pos, d, e2, c)) != 0)
        set_color__FP13EFC_TBL_PARAMP11classEFFECTUs(e, r, b);
    return r;
}
