// Emf3_init  0x3be210  (324 B)  from emf3.cpp
// Straight-line EMF3 initialiser.  Installs five function pointers at
// +0x698/+0x69c/+0x6c8/+0x6a0/+0x6ac (0x3be150, 0x3bbfa0, 0x3bc0d0,
// 0x3bbd20, 0x3bbba0), ORs 0x00051200 into +0x710 and 0x77000000000 into the
// 64-bit word at +0x448, sets the character state bytes at +0x15..+0x17 to
// 1/0/0, and runs three weapon_equip calls:
//   (pEm, 191, 0, 0, 8, 0, -1)
//   (pEm, 192, 0, 0, 9, 0, -1)
//   (pEm,   0, 0, 0, 0, 0, -1)
// It then sets +0x4d3 = 3, clears the free block (+0x9a0) dwords at +4/+8,
// shorts at +12/+16/+14 (in that order), bytes at +0x12/+0x13/+0x16/+0x19,
// ORs 0x90 into motion+0x34, and sets +0x75e = -1.
//
// The first three byte stores are at pEm+0x15..0x17, NOT the free block; only
// the later clears use pFree = pEm+0x9a0.  The five function-pointer stores
// must use link-time extern symbols (lui/addiu); integer casts become
// lui/ori.  Verified byte-exact.

class classEMNPC_CORE {
public:
    char pad[0x9c0];
};

extern char g_emf3_fn_698;
extern char g_emf3_fn_69c;
extern char g_emf3_fn_6c8;
extern char g_emf3_fn_6a0;
extern char g_emf3_fn_6ac;
extern "C" void weapon_equip(void *, int, int, int, int, int, int);

void Emf3_init(classEMNPC_CORE *pEm)
{
    char *p = (char *)pEm;
    char *pFree = p + 0x9a0;
    *(void **)(p + 0x698) = &g_emf3_fn_698;
    *(void **)(p + 0x69c) = &g_emf3_fn_69c;
    *(void **)(p + 0x6c8) = &g_emf3_fn_6c8;
    *(void **)(p + 0x6a0) = &g_emf3_fn_6a0;
    *(void **)(p + 0x6ac) = &g_emf3_fn_6ac;
    *(unsigned int *)(p + 0x710) |= 0x00051200;
    *(unsigned long *)(p + 0x448) |= 0x77000000000UL;
    p[0x15] = 1;
    p[0x16] = 0;
    p[0x17] = 0;
    weapon_equip(pEm, 0xbf, 0, 0, 8, 0, -1);
    weapon_equip(pEm, 0xc0, 0, 0, 9, 0, -1);
    weapon_equip(pEm, 0, 0, 0, 0, 0, -1);
    p[0x4d3] = 3;
    *(unsigned int *)(pFree + 4) = 0;
    *(unsigned int *)(pFree + 8) = 0;
    *(unsigned short *)(pFree + 12) = 0;
    *(unsigned short *)(pFree + 16) = 300;
    *(unsigned short *)(pFree + 14) = 0;
    pFree[0x12] = 0;
    pFree[0x13] = 0;
    pFree[0x16] = 0;
    pFree[0x19] = 0;
    void *motion = *(void **)(p + 0x21c);
    *(unsigned int *)((char *)motion + 0x34) |= 0x90;
    p[0x75e] = -1;
}
