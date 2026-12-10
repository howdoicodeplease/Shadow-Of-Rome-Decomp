// set_down_efc  0x1b45e0  (112 B)  from character.cpp
// get_sndatr_id(&DAT_004b1f54, buf, parts + no*0x40 + 0x30, 10.0f) then
// Set_down_efc(same pointer, buf[0], a2).  The +0xe0 member is re-read after
// the call, and the .sdata attribute on DAT_004b1f54 yields the gp-relative
// addiu.  A 16-byte buffer places the local at sp+0x40.  Verified byte-exact.

class classCHARACTER {
public:
    char pad0[0xe0];
    char *mpParts;
};

extern unsigned int DAT_004b1f54 __attribute__((section(".sdata")));
extern "C" void get_sndatr_id__12classSND_ATRFPA4_UcPff(
    void *, unsigned char (*)[4], float *, float);
extern "C" void Set_down_efc__FPfUiUi(float *, unsigned int, unsigned int);

extern "C" void set_down_efc__14classCHARACTERFii(classCHARACTER *self, int no,
                                                    int a2)
{
    unsigned char buf[16];
    get_sndatr_id__12classSND_ATRFPA4_UcPff(
        &DAT_004b1f54, (unsigned char (*)[4])buf,
        (float *)(self->mpParts + no * 0x40 + 0x30), 10.0f);
    Set_down_efc__FPfUiUi(
        (float *)(self->mpParts + no * 0x40 + 0x30),
        buf[0], a2);
}
