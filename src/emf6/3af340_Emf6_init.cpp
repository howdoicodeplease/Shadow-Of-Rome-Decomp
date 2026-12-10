// Emf6_init  0x3af340  (224 B)  from emf6.cpp
// EMF6 initialiser, a sibling of Emf3_init.  Human_init first, then installs
// four function pointers at +0x698/+0x69c/+0x6c8/+0x6b8 (0x3af2f0,
// 0x3ace90, 0x3acee0, 0x3ace40), runs weapon_equip(p,191,...,8) and
// (p,192,...,9), masks +0x710 with 0xfff7ffff, sets +0x4d3 = 3, ORs 0x3600
// back into +0x710, ORs 0x77000000000 into the 64-bit word at +0x448, sets
// +0x75e = -1, and finishes with Human_init_last(p).
//
// The three middle pointer addresses are 0x3ace90/0x3acee0/0x3ace40, which
// encode as lui 0x3b + negative addiu, not 0x3bcexx.  Verified byte-exact.

class classEMNPC_CORE {
public:
    char pad[0x1000];
};

extern char g_emf6_fn_698;
extern char g_emf6_fn_69c;
extern char g_emf6_fn_6c8;
extern char g_emf6_fn_6b8;
extern "C" void Human_init(void *);
extern "C" void Human_init_last(void *);
extern "C" void weapon_equip(void *, int, int, int, int, int, int);

void Emf6_init(classEMNPC_CORE *p)
{
    char *q = (char *)p;
    Human_init(p);
    *(void **)(q + 0x698) = &g_emf6_fn_698;
    *(void **)(q + 0x69c) = &g_emf6_fn_69c;
    *(void **)(q + 0x6c8) = &g_emf6_fn_6c8;
    *(void **)(q + 0x6b8) = &g_emf6_fn_6b8;
    weapon_equip(p, 0xbf, 0, 0, 8, 0, -1);
    weapon_equip(p, 0xc0, 0, 0, 9, 0, -1);
    *(int *)(q + 0x710) &= 0xfff7ffff;
    q[0x4d3] = 3;
    *(int *)(q + 0x710) |= 0x3600;
    *(unsigned long *)(q + 0x448) |= 0x77000000000UL;
    q[0x75e] = -1;
    Human_init_last(p);
}
