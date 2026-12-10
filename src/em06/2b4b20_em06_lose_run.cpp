class EM_STATE {
public:
    char pad0[0x10];
    float m10;
    char pad1[0x16 - 0x14];
    short m16;
    char pad2[0x22 - 0x18];
    unsigned char m22;
};

class EM_MAN {
public:
    char pad0[0x630];
    unsigned char m630;
    unsigned char m631;
    unsigned char m632;
    unsigned char m633;
    char pad1[0x698 - 0x634];
    unsigned char m698;
};

class classEMNPC_EX {
public:
    char pad0[0x73a];
    unsigned char m73a;
    char pad1[0x9a0 - 0x73b];
    EM_STATE m9a0;
    char pad2[0xa00 - 0x9c4];
    EM_MAN *m0a00;
};

void em06_lose_run(classEMNPC_EX *p)
{
    EM_STATE *st = &p->m9a0;
    switch (p->m73a) {
    case 0: {
        EM_MAN *q = p->m0a00;
        q->m630 = 3;
        q->m631 = 0;
        q->m632 = 0;
        q->m633 = 0;
        q->m698 = 0;
        st->m16 = 0;
        st->m10 = 50.0f;
        st->m22 = 0;
        p->m73a = 1;
        break;
    }
    case 1:
        break;
    }
}
