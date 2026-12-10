// Wp0c_after_prog  0x2716c0  (168 bytes)  from c_weapon.cpp
// Wp0c_after_prog.  When the spin value at +0x540 is non-zero, rotates the two
// sub-objects at mD0+0x2a0 and mD0+0x380 by -/+spin; then updates the model at
// +0x50 and repeats the rotations with the signs swapped.
//
// The zero test must be against a local `float zero = 0.0f;` rather than the
// literal: that makes MWCC emit `c.eq.s value,zero` (value as fs) as retail
// does, while `p->m540 != 0.0f` canonicalises the constant into fs.  Each
// mD0 access is reloaded after the calls.

class classWEAPON {
public:
    char pad0[0x50];
    char m50[0x80];
    char *mD0;
    char pad2[0x540 - 0xd4];
    float m540;
};

extern "C" void FUN_00103518(void *, void *, float);
extern "C" void update_matrix__15classMODEL_BASEFUi(void *, unsigned int);

void Wp0c_after_prog(classWEAPON *p)
{
    float zero = 0.0f;
    if (p->m540 != zero) {
        FUN_00103518(p->mD0 + 0x2a0, p->mD0 + 0x2a0, -p->m540);
        FUN_00103518(p->mD0 + 0x380, p->mD0 + 0x380, p->m540);
    }
    update_matrix__15classMODEL_BASEFUi((char *)p + 0x50, 0);
    if (p->m540 != zero) {
        FUN_00103518(p->mD0 + 0x2a0, p->mD0 + 0x2a0, p->m540);
        FUN_00103518(p->mD0 + 0x380, p->mD0 + 0x380, -p->m540);
    }
}
