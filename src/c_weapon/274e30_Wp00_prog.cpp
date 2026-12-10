// Wp00_prog  0x274e30  (164 bytes)  from c_weapon.cpp
// Wp00_prog.  Runs only when the weapon's two mode bytes at +0x397/+0x398 are
// both 9 (the second must *not* be 9).  It averages the three +0x30/+0xf0
// float pairs of the sub-object at +0xe0, packs them with 1.0f into a local
// float[4] and forwards them to Set_all_tbl_efc_pos(37, 1024, v).
//
// The sub-object pointer must be read through the member for every component
// (`p->mE0->...`), which is what makes MWCC reload +0xe0 three times as retail
// does.  Wp03_prog/Wp11_prog are the same body with ids 38/39.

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

void Wp00_prog(classWEAPON *p)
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
    Set_all_tbl_efc_pos__FUsUiPf(37, 1024, v);
}
