// om29_init  0x3f1450  (172 B)  from om29.cpp
// Initialises the OM29 object.  Sets m14/m15 = 1, m16/m17 = 0, clears +0x270,
// runs parts_disp_change(sub,0,21) on the +0x50 subobject, sets +0x304 = 10,
// adds 2000.0f to sub+0x44, then calls
// Set_all_tbl_efc_obj(72,p,0,0,129,1024) and
// se_call(0x00290b00,p,p+0x90,0,0,0).
//
// An explicit `sub = q + 0x50` local is required: using q+0x50 inline lets
// MWCC drop the saved s1 register and shrink the frame to 32 bytes (160 B).
// The se_call request is 0x00290b00 (lui 0x29), not 0x00090b00.  Verified
// byte-exact.

class classOM {
public:
    char pad[0x400];
};

extern "C" void parts_disp_change(void *, int, int);
extern "C" void Set_all_tbl_efc_obj(unsigned short, void *, float *,
                                     unsigned char, unsigned char,
                                     unsigned int);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int,
                        signed char, unsigned char);

void om29_init(classOM *p)
{
    char *q = (char *)p;
    char *sub = q + 0x50;
    q[0x14] = 1;
    q[0x15] = 1;
    q[0x16] = 0;
    q[0x17] = 0;
    *(short *)(q + 0x270) = 0;
    parts_disp_change(sub, 0, 21);
    *(short *)(q + 0x304) = 10;
    float f = *(float *)(sub + 0x44) + 2000.0f;
    *(float *)(sub + 0x44) = f;
    Set_all_tbl_efc_obj(72, p, (float *)0, 0, 129, 1024);
    se_call(0x00290b00, (unsigned int)p, (float *)(q + 0x90), 0, 0, 0);
}
