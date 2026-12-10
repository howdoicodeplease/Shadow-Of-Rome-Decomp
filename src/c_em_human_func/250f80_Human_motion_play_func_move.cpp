class classEMNPC_EX;

class classMOTION_SPLINE {
public:
    unsigned char motion_no_get(unsigned int);
};

class classEMNPC_EX {
public:
    char pad0[0x21c];
    classMOTION_SPLINE *m21c;
    char pad1[0xa1c - 0x220];
    void (*m0a1c)(classEMNPC_EX *, unsigned char);
};

void Human_motion_play_func_move(classEMNPC_EX *p)
{
    if (p->m0a1c != 0) {
        unsigned char n = p->m21c->motion_no_get(0);
        p->m0a1c(p, n);
    }
}
