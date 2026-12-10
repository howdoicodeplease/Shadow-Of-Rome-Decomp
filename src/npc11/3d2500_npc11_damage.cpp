class classEMNPC_EX {
public:
    unsigned char pad0[0x738];
    unsigned char m738;
};

struct T { double d; };
extern T g_damage_tbl __attribute__((section(".sdata")));

void npc11_damage(classEMNPC_EX* p)
{
    T t = g_damage_tbl;
    ((void (*)(classEMNPC_EX*))(*(unsigned int*)((unsigned int*)&t + *(unsigned char*)((char*)p + 0x738))))(p);
}
