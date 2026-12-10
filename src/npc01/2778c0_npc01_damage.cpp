class classEMNPC_EX {
public:
    unsigned char pad0[0x738];
    unsigned char m738;
};

struct T { double d[3]; };
extern const T g_damage_tbl;

void Em09_alert_off_check(classEMNPC_EX* p);

void npc01_damage(classEMNPC_EX* p)
{
    T t = g_damage_tbl;
    ((void (*)(classEMNPC_EX*))(*(unsigned int*)((unsigned int*)&t + *(unsigned char*)((char*)p + 0x738))))(p);
    Em09_alert_off_check(p);
}
