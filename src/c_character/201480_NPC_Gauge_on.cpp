extern unsigned char g_base[];
extern unsigned char g_flags[];

void NPC_Gauge_on(unsigned char val)
{
    unsigned char i = 0;
    unsigned char* p = g_base;
    while (i < 3) {
        if (p[0x43d5] == 0) {
            g_flags[i] = val;
            return;
        }
        p++;
        i++;
    }
}
