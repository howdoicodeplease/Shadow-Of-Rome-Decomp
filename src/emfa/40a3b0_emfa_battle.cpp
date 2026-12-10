class classEMNPC_EX {
public:
    unsigned char pad0[0x9b9];
    unsigned char m9b9;
};

#pragma pack(1)
struct T { double d; float f; };
#pragma pack()
extern const T g_damage_tbl;

void emfa_battle(classEMNPC_EX* p)
{
    T t = g_damage_tbl;
    ((void (*)(classEMNPC_EX*))(*(unsigned int*)((unsigned int*)&t + *(unsigned char*)((char*)p + 0x9b9))))(p);
}
