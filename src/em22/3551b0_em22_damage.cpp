class classEMNPC_EX {
public:
    unsigned char pad0[0x9ba];
    unsigned char m9ba;
};

extern "C" void em22_get_info__FP13classEMNPC_EX(classEMNPC_EX*);
extern "C" void em22_guard_ck_sub__FP13classEMNPC_EX(classEMNPC_EX*);

struct T { double d; };
extern T g_damage_tbl __attribute__((section(".sdata")));

void em22_damage(classEMNPC_EX* p)
{
    T t = g_damage_tbl;
    em22_get_info__FP13classEMNPC_EX(p);
    em22_guard_ck_sub__FP13classEMNPC_EX(p);
    ((void (*)(classEMNPC_EX*))(*(unsigned int*)((unsigned int*)&t + *(unsigned char*)((char*)p + 0x9ba))))(p);
}
