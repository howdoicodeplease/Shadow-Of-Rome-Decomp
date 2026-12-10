class classEMNPC_EX {
public:
    char pad0[0x16];
    unsigned char m16;
    unsigned char m17;
    char pad1[0x4cd - 0x18];
    signed char m4cd;
    char pad2[0x739 - 0x4ce];
    unsigned char m739;
    char pad3[0x9a0 - 0x73a];
    char m9a0[0x60];
};

void em2e_set_action(classEMNPC_EX *p, unsigned char action)
{
    char *q = p->m9a0;
    if (action == 39) {
        action = 39;
    }
    if (*(unsigned char *)(q + 0x28) != 1) {
        *(unsigned char *)(q + 0x29) = action;
    }
    else {
        *(unsigned char *)(q + 0x29) = p->m16;
    }
    *(unsigned char *)(q + 0x28) = 1;
    if (p->m4cd < 0) {
        p->m4cd = 1;
    }
    *(unsigned char *)(q + 0x3a) = 0;
    *(unsigned char *)(q + 0x2a) = 0;
    *(unsigned char *)(q + 0x2b) = 0;
    p->m16 = action;
    p->m17 = 0;
    p->m739 = 0;
}
