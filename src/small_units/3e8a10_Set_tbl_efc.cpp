// Set_tbl_efc  0x3e8a10  (168 B)  from efc_table.cpp
// Indexes the EFC table at 0x4935c0 by (a&0xffff)*8, then the per-entry data
// array by (b&0xffff)*4.  Entries whose kind is 0x02000000 are skipped when
// 0x551403 bit 0 is set.  Otherwise Set_single_package_effect(data,c) and,
// when it returns non-null, set_color(entry,r,b); returns r.  The call must
// use assignment-in-condition for retail branch-delay scheduling.
// Verified byte-exact.

extern unsigned char DAT_004935c0;
extern unsigned char DAT_00551403;
extern "C" void *Set_single_package_effect__FP12EFC_SET_DATAUi(void *, unsigned int);
extern "C" void set_color__FP13EFC_TBL_PARAMP11classEFFECTUs(void *, void *, unsigned short);

void *Set_tbl_efc(unsigned short a, unsigned short b, unsigned int c)
{
    void *e = (void *)((char *)&DAT_004935c0 + (a & 0xffff) * 8);
    void *data = *(void **)((char *)*(void **)e + (b & 0xffff) * 4);
    if (*(unsigned int *)((char *)e + 4) == 0x02000000 && (DAT_00551403 & 1) != 0)
        return 0;
    void *r;
    if ((r = Set_single_package_effect__FP12EFC_SET_DATAUi(data, c)) != 0)
        set_color__FP13EFC_TBL_PARAMP11classEFFECTUs(e, r, b);
    return r;
}
