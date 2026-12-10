// Recovered from pl_common.cpp: Pl_move_damage_hide at 0x1608c0, 256 bytes.
// Damage hide: writes 2 to 0x5233a4; state 0 runs com_damage_init(8,...,10), bumps and clears m66f, applies Pos_set(0,0,45) when m17 is clear, and advances; state 1 adds 0xc00 or 0x1004400 to the low byte of +0x14 depending on the sign of m382.

#ifndef RECOVERED_PL_MOVE_DAMAGE_HIDE_CPP
#define RECOVERED_PL_MOVE_DAMAGE_HIDE_CPP

class classPLAYER;
extern unsigned int DAT_005233a4 __attribute__((section(".data")));
extern "C" void com_damage_init(void *, int, int, int, int, signed char);
extern "C" int com_damage_move(void *);
extern "C" void Pos_set(void *, float, float, float);

unsigned int Pl_move_damage_hide(classPLAYER *pPl)
{
    unsigned char *p = (unsigned char *)pPl;
    unsigned int ret = 0;
    DAT_005233a4 = 2;
    switch (p[0x16]) {
    case 0:
        com_damage_init(pPl, 8, 0, 0, 10, 0);
        *(signed char *)(p + 0x66f) += 1;
        if (p[0x17] == 0)
            Pos_set(pPl, 0.0f, 0.0f, 45.0f);
        p[0x66f] = 0;
        p[0x16]++;
    case 1:
        if (com_damage_move(pPl) != 0) {
            if (*(short *)(p + 0x382) >= 0)
                *(unsigned int *)(p + 0x14) = (unsigned int)p[0x14] + 0xc00;
            else
                *(unsigned int *)(p + 0x14) = (unsigned int)p[0x14] + 0x1004400;
            ret = 1;
        }
        break;
    }
    return ret;
}

#endif
