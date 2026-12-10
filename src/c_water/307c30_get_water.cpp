// get_water  0x307c30  (80 bytes)  from c_water.cpp
// classWATER::get_water.  Resolves the water surface from either the object's
// own +8 slot (when the argument is null) or the int at arg-12, returning the
// value plus 16 or null when the slot value is zero.
//
// Each branch must use a result variable with the *null* case first
// (`if (v == 0) ret = 0; else ret = v + 16;`).  The natural `!= 0` order makes
// MWCC lay the success block inline and branch to the zero block, while the
// null-first order gives retail's `bnez v -> success` with the success block
// out of line as `b epilogue; addiu v0,v0,16` and the zero block falling
// through as `b epilogue; move v0,zero`.

class classWATER_SURFACE {
};

class classWATER {
public:
    char pad0[8];
    int m8;

    void *get_water(classWATER_SURFACE *p);
};

void *classWATER::get_water(classWATER_SURFACE *p)
{
    void *ret;
    if (p == 0) {
        if (m8 == 0) {
            ret = 0;
        }
        else {
            ret = (void *)(m8 + 16);
        }
    }
    else {
        int v = *(int *)((char *)p - 12);
        if (v == 0) {
            ret = 0;
        }
        else {
            ret = (void *)(v + 16);
        }
    }
    return ret;
}
