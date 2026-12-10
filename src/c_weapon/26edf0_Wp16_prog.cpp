// Wp16_prog  0x26edf0  (296 bytes)  from c_weapon.cpp
// Wp16_prog.  For weapon modes 9/9 (the second mode must not be 9) it maps the
// byte at +2 to a Set_all_tbl_efc_pos call, always with 1024 and the float
// buffer at +0x90: 22->74, 26->76, 27->75, 25/31->9 then 47, 41->80, 200->79.
//
// The cases are listed 22, 26, 27, 25, 31, 41, 200 so the reverse dispatcher
// emits retail's 200, 41, 31, 25, 27, 26, 22 chain; 31 and 25 share one body.

class classWEAPON {
public:
    char pad0[2];
    unsigned char m2;
    char pad1[0x90 - 3];
    float m90[4];
    char pad2[0x397 - 0xa0];
    signed char m397;
    signed char m398;
};

extern "C" void Set_all_tbl_efc_pos__FUsUiPf(unsigned short, unsigned int,
                                              float *);

void Wp16_prog(classWEAPON *p)
{
    if (p->m397 != 9) {
        return;
    }
    if (p->m398 == 9) {
        return;
    }
    switch (p->m2) {
    case 22:
        Set_all_tbl_efc_pos__FUsUiPf(74, 1024, p->m90);
        break;
    case 26:
        Set_all_tbl_efc_pos__FUsUiPf(76, 1024, p->m90);
        break;
    case 27:
        Set_all_tbl_efc_pos__FUsUiPf(75, 1024, p->m90);
        break;
    case 25:
    case 31:
        Set_all_tbl_efc_pos__FUsUiPf(9, 1024, p->m90);
        Set_all_tbl_efc_pos__FUsUiPf(47, 1024, p->m90);
        break;
    case 41:
        Set_all_tbl_efc_pos__FUsUiPf(80, 1024, p->m90);
        break;
    case 200:
        Set_all_tbl_efc_pos__FUsUiPf(79, 1024, p->m90);
        break;
    }
}
