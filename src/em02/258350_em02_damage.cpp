class classEMNPC_EX {
public:
    unsigned char pad0[0x738];
    unsigned char m738;
};

#pragma pack(1)
struct T { double d[2]; float f; };
#pragma pack()
extern const T g_damage_tbl;

void em02_damage(classEMNPC_EX* p)
{
    T t = g_damage_tbl;
    ((void (*)(classEMNPC_EX*))(*(unsigned int*)((unsigned int*)&t + *(unsigned char*)((char*)p + 0x738))))(p);
}
