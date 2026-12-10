class classEMNPC_EX;
class classMOTION_SPLINE {
public:
    void frame_add_set(int frame, unsigned int attr);
};

class classEMNPC_EX {
public:
    unsigned char pad0[0x21c];
    classMOTION_SPLINE* mpMotion_spline;
    unsigned char pad1[0x739 - 0x220];
    unsigned char m739;
    unsigned char pad2[0x9a0 - 0x73a];
    unsigned char m9a0[0x24];
};

extern float g_damage_tbl __attribute__((section(".sdata")));
void Human_damage_quit(classEMNPC_EX* p);

void emfa_ex_damage(classEMNPC_EX* p)
{
    char* s = (char*)p + 0x9a0;
    float f;
    *(float*)((unsigned int)&f) = g_damage_tbl;
    int r = ((int (*)(classEMNPC_EX*))(*(unsigned int*)((unsigned int*)&f + *(unsigned char*)((char*)p + 0x739))))(p);
    if (r != 0) {
        s[0x20] = 0;
        p->mpMotion_spline->frame_add_set(0, 0);
        Human_damage_quit(p);
    }
}
