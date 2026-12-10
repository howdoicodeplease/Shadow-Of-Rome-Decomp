class classADJ_SCR_CYLINDER {
public:
    void vertical_size_set(float, float, int);
};

class classEMNPC_EX {
public:
    unsigned char pad0[0x300];
    float m300;
    unsigned char pad1[0x3b0 - 0x304];
    unsigned char m3b0[0x9a5 - 0x3b0];
    signed char m9a5;
};

void em2b_move(classEMNPC_EX* p)
{
    if (p->m9a5 != 0) {
        ((classADJ_SCR_CYLINDER *)((char *)p + 0x3b0))->vertical_size_set(p->m300 / 2.0f, 0.0f, 0);
    } else {
        ((classADJ_SCR_CYLINDER *)((char *)p + 0x3b0))->vertical_size_set(p->m300, 0.0f, 0);
    }
}
