class classEMNPC_EX {
public:
    unsigned char pad0[0x738];
    unsigned char m738;
    unsigned char pad1[0x7c7 - 0x739];
    unsigned char m7c7;
};

struct T { double d; };
extern T g_damage_tbl __attribute__((section(".sdata")));

void Em06_damage(classEMNPC_EX* p)
{
    T t = g_damage_tbl;
    unsigned char* q = (unsigned char*)p;
    q[0x7c7] = 1;
    ((void (*)(classEMNPC_EX*))(*(unsigned int*)((unsigned int*)&t + q[0x738])))(p);
}
