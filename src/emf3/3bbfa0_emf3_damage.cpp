class classEMNPC_EX {
public:
    unsigned char pad0[0x9b7];
    unsigned char m9b7;
};

struct T { double d; };
extern T g_damage_tbl __attribute__((section(".sdata")));

void emf3_damage(classEMNPC_EX* p)
{
    T t = g_damage_tbl;
    ((void (*)(classEMNPC_EX*))(*(unsigned int*)((unsigned int*)&t + *(unsigned char*)((char*)p + 0x9b7))))(p);
}
