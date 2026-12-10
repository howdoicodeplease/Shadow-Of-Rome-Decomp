class classEMNPC_EX {
public:
    unsigned char pad0[0x738];
    unsigned char m738;
    unsigned char pad1[0x75f - 0x739];
    signed char m75f;
    unsigned char pad2[0x7c2 - 0x760];
    short m7c2;
};

#pragma pack(1)
struct T { double d[4]; float f; };
#pragma pack()
extern const T g_damage_tbl;
extern signed char DAT_004e7cff;

void em09_damage(classEMNPC_EX* p)
{
    T t = g_damage_tbl;
    ((void (*)(classEMNPC_EX*))(*(unsigned int*)((unsigned int*)&t + *(unsigned char*)((char*)p + 0x738))))(p);
    if (DAT_004e7cff != 0) {
        *(signed char*)((char*)p + 0x75f) = 0;
        *(short*)((char*)p + 0x7c2) = 0;
    }
}
