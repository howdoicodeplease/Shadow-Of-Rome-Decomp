class classEMNPC_EX {
public:
    unsigned char pad0[0x738];
    unsigned char m738;
};

struct SUB { unsigned char pad[0x45]; unsigned char flag; };

struct T { double d[2]; };
extern const T g_damage_tbl;

void em43_move_normal(classEMNPC_EX* p)
{
    SUB* s = (SUB*)((char*)p + 0x9a0);
    T t = g_damage_tbl;
    int r = ((int (*)(classEMNPC_EX*))(*(unsigned int*)((unsigned int*)&t + *(unsigned char*)((char*)p + 0x738))))(p);
    if (r != 0) {
        s->flag = 1;
    }
}
