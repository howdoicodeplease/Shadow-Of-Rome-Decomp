class classOBJ_MODEL;

class classOM {
public:
    char pad0[0x14];
    unsigned char m14;
    unsigned char m15;
    unsigned char m16;
    unsigned char m17;
    char pad1[0x270 - 0x18];
    short m270;
    char pad2[0x304 - 0x272];
    short m304;
};

extern float DAT_004956f0;

void Set_Fire_ev(float *, classOBJ_MODEL *, unsigned char, unsigned char,
                 unsigned char, short, unsigned short, unsigned char, float);

void om0f_init(classOM *p)
{
    p->m14 = 1;
    p->m15 = 1;
    p->m16 = 0;
    p->m17 = 0;
    Set_Fire_ev(&DAT_004956f0, (classOBJ_MODEL *)p, 0, 2, 7, -15, 4096, 0, 0.0f);
    p->m270 = 0;
    p->m304 = 0;
}
