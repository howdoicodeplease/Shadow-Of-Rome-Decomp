// Wp03_prog  0x274d80  (164 bytes)  from c_weapon.cpp
// Wp03_prog.  Same body as Wp00_prog (see that file): both mode bytes must be
// 9, then the averaged +0x30/+0xf0 float triple and 1.0f are forwarded to
// Set_all_tbl_efc_pos(38, 1024, v).

class WEAPON_SUB {
public:
    char pad0[0x30];
    float m30;
    float m34;
    float m38;
    char pad1[0xf0 - 0x3c];
    float mF0;
    float mF4;
    float mF8;
};

class classWEAPON {
public:
    char pad0[0xe0];
    WEAPON_SUB *mE0;
    char pad1[0x397 - 0xe4];
    signed char m397;
    signed char m398;
};

extern "C" void Set_all_tbl_efc_pos__FUsUiPf(unsigned short, unsigned int,
                                              float *);

void Wp03_prog(classWEAPON *p)
{
    if (p->m397 != 9) {
        return;
    }
    if (p->m398 == 9) {
        return;
    }
    float v[4];
    v[0] = (p->mE0->m30 + p->mE0->mF0) / 2.0f;
    v[1] = (p->mE0->m34 + p->mE0->mF4) / 2.0f;
    v[2] = (p->mE0->m38 + p->mE0->mF8) / 2.0f;
    v[3] = 1.0f;
    Set_all_tbl_efc_pos__FUsUiPf(38, 1024, v);
}
