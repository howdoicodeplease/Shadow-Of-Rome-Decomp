class classEMNPC_EX {
public:
    unsigned char pad0[0x17];
    unsigned char m17;
};

struct EMF4_FREE {
    unsigned char pad0[0x18];
    unsigned char m18;
    unsigned char m19;
};

void emf4_think_down(classEMNPC_EX* em, EMF4_FREE* free)
{
    switch (free->m19) { case 0:
    if (em->m17 > 2) {
    free->m18 = 2;
    free->m19 = 0; }
    break; }
}

