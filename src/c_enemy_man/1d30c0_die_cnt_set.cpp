extern unsigned int g_die_flag;

struct classEMNPC_CORE {
    unsigned char pad0[0x450];
    unsigned char m450;
    unsigned char pad1[0x77f - 0x451];
    unsigned char m77f;
    unsigned char pad2[0x7ce - 0x780];
    signed char m7ce;
};

class classENEMY_MAN {
public:
    void die_cnt_set(classEMNPC_CORE* enemy);
};

void classENEMY_MAN::die_cnt_set(classEMNPC_CORE* enemy)
{
    unsigned int base = (unsigned int)this;
    if (enemy->m77f != 0) {
        return;
    }
    enemy->m77f = 1;
    unsigned int idx = enemy->m450;
    unsigned int off = idx * 4;
    (*(int *)((char *)(off + base) + 0x28c))++;
    if (g_die_flag & 4) {
        return;
    }
    signed char type = enemy->m7ce;
    if (type == -1) {
        return;
    }
    if (type >= 6) {
        return;
    }
    if (enemy->m450 >= 4) {
        return;
    }
    unsigned int off2 = (unsigned int)(type * 4);
    (*(int *)((char *)(off2 + base) + 0x2d4))++;
}
