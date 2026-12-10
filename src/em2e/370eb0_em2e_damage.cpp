class classEMNPC_EX {
public:
    unsigned char pad0[0x9d3];
    unsigned char m9d3;
};

struct T { double d; };
extern T g_damage_tbl __attribute__((section(".sdata")));

void em2e_damage(classEMNPC_EX* p)
{
    T t = g_damage_tbl;
    ((void (*)(classEMNPC_EX*))(*(unsigned int*)((unsigned int*)&t + *(unsigned char*)((char*)p + 0x9d3))))(p);
}
