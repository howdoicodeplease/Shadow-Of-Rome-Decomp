// Recovered from c_math_tbl.cpp: __ct at 0x2affe0, 248 bytes.
// small thread: classMATH_TBL ctor

#ifndef RECOVERED___CT_CPP
#define RECOVERED___CT_CPP

// classMATH_TBL::classMATH_TBL  0x2affe0  (248 bytes)  from c_math_tbl.cpp
// Fills the 4096-entry sine table, then the 2048-entry table of float bit
// patterns.

union _MATHTBL_IF {
    float f;
    int i;
};

class classMATH_TBL {
public:
    classMATH_TBL(void);
};

extern float DAT_0053e840[4096];
extern int DAT_00542840[2048];
extern char DAT_004a0590[];

extern "C" int printf(const char *, ...);
extern "C" float sinf(float);
extern "C" float sqrtf(float);

classMATH_TBL::classMATH_TBL(void)
{
    unsigned int i;

    printf(DAT_004a0590);
    for (i = 0; i < 4096; i++)
        DAT_0053e840[i] = sinf(6.2831855f * i / 4096.0f);
    {
        unsigned int i;
        _MATHTBL_IF n;

        for (i = 0; i < 2048; i++) {
            n.f = sqrtf(0.00048828125f);
            DAT_00542840[i] = n.i;
        }
    }
}

#endif
