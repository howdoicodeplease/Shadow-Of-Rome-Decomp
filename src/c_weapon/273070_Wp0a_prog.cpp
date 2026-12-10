// Wp0a_prog  0x273070  (212 bytes)  from c_weapon.cpp
// Wp0a_prog.  Switches on the weapon mode byte at +0x397: mode 6 calls
// throw_dir_x_set when the +0x4e1 byte is set; mode 9 runs the same averaged
// +0x30/+0xf0 float body as Wp03_prog and forwards it to
// Set_all_tbl_efc_pos(38, 1024, v).  Other modes do nothing.
//
// Cases are listed 6 then 9 so the reverse dispatcher emits retail's 9-then-6
// probes with the bodies in source order.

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
    char pad2[0x4e1 - 0x399];
    signed char m4e1;
};

extern "C" void Set_all_tbl_efc_pos__FUsUiPf(unsigned short, unsigned int,
                                              float *);
extern "C" void throw_dir_x_set__11classWEAPONFv(void *);

void Wp0a_prog(classWEAPON *p)
{
    switch (p->m397) {
    case 6:
        if (p->m4e1 != 0) {
            throw_dir_x_set__11classWEAPONFv(p);
        }
        break;
    case 9:
        if (p->m398 == 9) {
            return;
        }
        {
            float v[4];
            v[0] = (p->mE0->m30 + p->mE0->mF0) / 2.0f;
            v[1] = (p->mE0->m34 + p->mE0->mF4) / 2.0f;
            v[2] = (p->mE0->m38 + p->mE0->mF8) / 2.0f;
            v[3] = 1.0f;
            Set_all_tbl_efc_pos__FUsUiPf(38, 1024, v);
        }
        break;
    }
}
