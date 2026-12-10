// Recovered from area0f4.cpp: a0f4_duck_num_disp at 0x3fed90, 572 bytes.

#ifndef RECOVERED_A0F4_DUCK_NUM_DISP_CPP
#define RECOVERED_A0F4_DUCK_NUM_DISP_CPP

class classAREA;
class classANM_SPR;

void se_call(unsigned int id, unsigned int no, float *pPos, unsigned int a, signed char b, unsigned char c);
extern "C" int spr_gp_disp(classANM_SPR *, unsigned int, unsigned int, int, int, int, int, unsigned int, int, int, unsigned short);

extern int DAT_004b206c __attribute__((section(".sdata")));
extern int DAT_004b2070 __attribute__((section(".sdata")));
extern int DAT_004be32c;
extern classANM_SPR DAT_004ffb00;

void a0f4_duck_num_disp(classAREA *pArea)
{
    int n;

    if (DAT_004b2070 > 0) {
        DAT_004b2070--;
    } else if (DAT_004b206c < DAT_004be32c) {
        se_call(0xa000400, 0xf4, 0, 0, 0, 0);
        DAT_004b206c++;
        DAT_004b2070 = 8;
    }
    spr_gp_disp(&DAT_004ffb00, 99, 20, 0x1600, 0x400, 0xfffff9, 2, 0x807f7f7f, 256, 256, 0);
    spr_gp_disp(&DAT_004ffb00, 59, 20, 0x1800, 0x400, 0xfffff9, 2, 0x807f7f7f, 256, 256, 0);
    n = DAT_004b206c / 100;
    spr_gp_disp(&DAT_004ffb00, n == 0 ? 45 : n + 35, 20, 0x1900, 0x400, 0xfffff9, 2, 0x807f7f7f, 256, 256, 0);
    n = DAT_004b206c / 10 % 10;
    spr_gp_disp(&DAT_004ffb00, n == 0 ? 45 : n + 35, 20, 0x19e0, 0x400, 0xfffff9, 2, 0x807f7f7f, 256, 256, 0);
    n = DAT_004b206c % 10;
    spr_gp_disp(&DAT_004ffb00, n == 0 ? 45 : n + 35, 20, 0x1ac0, 0x400, 0xfffff9, 2, 0x807f7f7f, 256, 256, 0);
}

#endif
