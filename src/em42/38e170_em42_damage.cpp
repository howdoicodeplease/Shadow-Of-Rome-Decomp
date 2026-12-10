class classEMNPC_EX {
public:
    unsigned char pad0[0x51c];
    void* mpWeapon;
    unsigned char pad1[0x738 - 0x520];
    unsigned char m738;
};

struct T { double d[2]; };
extern const T g_damage_tbl;
extern void* DAT_GP __attribute__((section(".sdata")));

void em42_damage(classEMNPC_EX* p)
{
    T t = g_damage_tbl;
    DAT_GP = (char*)p + 0x9a0;
    if (((unsigned char*)DAT_GP)[0x2a] != 0 && *(int*)((char*)p + 0x51c) == 0) {
        *(int*)((char*)DAT_GP + 0x30) = 0;
        ((unsigned char*)DAT_GP)[0x2a] = 0;
    }
    ((void (*)(classEMNPC_EX*))(*(unsigned int*)((unsigned int*)&t + *(unsigned char*)((char*)p + 0x738))))(p);
}
