#ifndef RECOVERED_C_EFFECT_COMMON_OVERLAY_SINGLE_SET_CPP
#define RECOVERED_C_EFFECT_COMMON_OVERLAY_SINGLE_SET_CPP

// Recovered from c_effect_common.cpp: classEFC_SYS_COMMON::overlay_single_set
// at 0x1ebd60, 168 bytes.
//
// Picks the overlay or extra set-data buffer from Buff_type, then packages
// entry No.  Each entry is a 112-byte slot whose payload starts at +16; the
// package helpers set the mode byte at +0x2b of the returned classEFFECT.
//
// The address expression must be written pointer-first,
// `(char *)(No * 112) + (unsigned int)pBuff + 16`: that keeps the index sum
// in the destination register and emits retail's `addu v0,v0,a0` followed by
// `addiu a0,v0,16`.  The natural `pBuff + No * 112 + 16` spelling makes MWCC
// emit `addu v0,a0,v0` and is two words off.  The expression is duplicated in
// both arms so the address computation stays inside each branch, as in retail.

class classOBJ_MODEL;
class EFC_SET_DATA { public: char pad[112]; };

class classEFFECT {
public:
    char pad0[0x2b];
    unsigned char m2b;
};

class classEFC_SYS_COMMON {
public:
    char pad0[0x34];
    unsigned char *mpOverlay_set_data_buff;
    unsigned char *mpExtra_set_data_buff;

    void overlay_single_set(unsigned int Attr, unsigned char No,
                            unsigned char Buff_type, classOBJ_MODEL *pObj,
                            float *Ofs, unsigned char Mat_no,
                            unsigned char Calc_flag);
};

classEFFECT *Set_single_package_effect(EFC_SET_DATA *pData,
                                       unsigned int Attr);
classEFFECT *Set_single_obj_package_effect(EFC_SET_DATA *pData,
                                           classOBJ_MODEL *pObj, float *Ofs,
                                           unsigned char Mat_no,
                                           unsigned char Calc_flag,
                                           unsigned int Attr);

void classEFC_SYS_COMMON::overlay_single_set(
    unsigned int Attr, unsigned char No, unsigned char Buff_type,
    classOBJ_MODEL *pObj, float *Ofs, unsigned char Mat_no,
    unsigned char Calc_flag)
{
    classEFFECT *pEfc;
    unsigned char *pBuff =
        Buff_type == 0 ? mpOverlay_set_data_buff : mpExtra_set_data_buff;

    if (pBuff == 0)
        return;
    if (pObj == 0)
        pEfc = Set_single_package_effect(
            (EFC_SET_DATA *)((char *)(No * 112) + (unsigned int)pBuff + 16),
            Attr);
    else
        pEfc = Set_single_obj_package_effect(
            (EFC_SET_DATA *)((char *)(No * 112) + (unsigned int)pBuff + 16),
            pObj, Ofs, Mat_no, Calc_flag, Attr);
    if (pEfc != 0)
        pEfc->m2b = No;
}

#endif
