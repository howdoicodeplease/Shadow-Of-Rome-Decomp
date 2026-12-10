// Omc4_prog  0x3eb750  (108 B)  from c_om.cpp
// classOM state-4 program.  If the state byte at +0x14 is clear, initialise it
// to 1, clear +0x15..+0x17 and the three words at +0x260/+0x264/+0x268, then
// call FUN_002222a0(pOm + 0x50).  Otherwise dispatch through the function table
// at 0x4939a0 with the byte at +0x15 as index, passing pOm.
//
// The table is a plain external array of `void (*)(classOM *)`; the indirect
// call keeps pOm in a0.  Verified byte-exact.

class classOM;

extern "C" void FUN_002222a0(void *);
extern void (*omc4_jmp_tbl[])(classOM *);

class classOM {
public:
    char pad14[0x14];
    unsigned char m14;
    unsigned char m15;
    unsigned char m16;
    unsigned char m17;
    char pad260[0x260 - 0x18];
    int m260;
    int m264;
    int m268;
};

void Omc4_prog(classOM *pOm);

void Omc4_prog(classOM *pOm)
{
    if (pOm->m14 == 0) {
        pOm->m14 = 1;
        pOm->m15 = 0;
        pOm->m16 = 0;
        pOm->m17 = 0;
        pOm->m260 = 0;
        pOm->m264 = 0;
        pOm->m268 = 0;
        FUN_002222a0((char *)pOm + 0x50);
    }
    else {
        omc4_jmp_tbl[pOm->m15](pOm);
    }
}
