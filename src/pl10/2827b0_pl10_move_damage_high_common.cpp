// Recovered from pl10.cpp: pl10_move_damage_high_common at 0x2827b0, 280 bytes.
// Damage high common: sets 0x5233a4=2; state 0 picks damage_init(6, m665, 60,10,0) for m15==58 (single-case switch) or damage_init(2, Dir_base_get(mE0,m468)^1, 60,-1,0), clears m66f and advances; state 1 on damage_move success either Pl_wait_param_set(0) when m382 >= 0 or adds 0x02004400 to the m14 byte as a 32-bit store, clears m66f and returns 1; otherwise 0.

#ifndef RECOVERED_PL10_MOVE_DAMAGE_HIGH_COMMON_CPP
#define RECOVERED_PL10_MOVE_DAMAGE_HIGH_COMMON_CPP

class classPLAYER {
public:
    char pad0[0x14];
    unsigned char m14;
    unsigned char m15;
    unsigned char m16;
    char pad1[0xe0 - 0x17];
    unsigned int mE0;
    char pad2[0x382 - 0xe4];
    short m382;
    char pad3[0x468 - 0x384];
    unsigned short m468;
    char pad4[0x665 - 0x46a];
    signed char m665;
    char pad5[0x66f - 0x666];
    unsigned char m66f;
};
extern int DAT_005233a4 __attribute__((section(".data")));
extern "C" void com_damage_init(classPLAYER *, int, int, int, int, signed char);
extern "C" int Dir_base_get(void *, int);
extern "C" int com_damage_move(classPLAYER *);
extern "C" int Pl_wait_param_set(classPLAYER *, int);

unsigned int pl10_move_damage_high_common(classPLAYER *pPl)
{
    int ret = 0;
    DAT_005233a4 = 2;
    switch (pPl->m16) {
    case 0:
        switch (pPl->m15) {
        case 58:
            com_damage_init(pPl, 6, pPl->m665, 60, 10, 0);
            break;
        default:
            com_damage_init(pPl, 2, Dir_base_get((void *)pPl->mE0, pPl->m468) ^ 1, 60, -1, 0);
            break;
        }
        pPl->m66f = 0;
        pPl->m16++;
    case 1:
        if (com_damage_move(pPl) != 0) {
            if (pPl->m382 >= 0)
                Pl_wait_param_set(pPl, 0);
            else
                *(unsigned int *)((char *)pPl + 0x14) = pPl->m14 + 0x02004400;
            pPl->m66f = 0;
            ret = 1;
        }
        break;
    }
    return ret;
}

#endif
