class classEMNPC_EX {
public:
    unsigned char pad0[0x738];
    unsigned char m738;
};

#pragma pack(1)
struct T { double d[2]; float f; };
#pragma pack()
extern const T g_damage_tbl;
extern void* DAT_GP __attribute__((section(".sdata")));

void em31_damage(classEMNPC_EX* p)
{
    T t = g_damage_tbl;
    DAT_GP = (char*)p + 0x9a0;
    ((void (*)(classEMNPC_EX*))(*(unsigned int*)((unsigned int*)&t + *(unsigned char*)((char*)p + 0x738))))(p);
}
