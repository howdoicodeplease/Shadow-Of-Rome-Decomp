class classEMNPC_EX;

struct T {
    int f[4];
};

extern T g_damage_tbl;

void em03_damage(classEMNPC_EX* p)
{
    T t = g_damage_tbl;
    ((void (*)(classEMNPC_EX *))((int *)&t)[*(unsigned char *)((char*)p + 0x738)])(p);
}
