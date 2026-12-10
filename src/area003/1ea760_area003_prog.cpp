// area003_prog  0x1ea760  (196 bytes)  from area003.cpp
// area003_prog.  With a zero argument it configures the weapon relation, cloud
// batch (1, 5632) and snow (0) and returns.  Otherwise it resolves the player
// work, runs act_atr_check twice on the global ACT_ATR at 0x4e8080 (params
// 1,5,0,255 then 1,5,1,255), and when both pass clears 0x4be2f8, sets 0x4be2fa
// to 2 and raises bit 0x800 of the flag word at 0x4ea16c.
//
// relation_weapon_type_set is a member of the gp-relative HIT_MAN at 0x4b1c08
// (`addiu a0,gp,-28264` with --gp 0x4b8a70).  The ACT_ATR object and the work
// manager are extern symbols so their arguments keep `lui`+`addiu` pairs.

class classAREA {
};

extern unsigned char DAT_004b1c08 __attribute__((section(".sdata")));
extern unsigned char DAT_004e69e0[];
extern unsigned char DAT_004e8080[];
extern unsigned char DAT_004be2f8;
extern unsigned char DAT_004be2fa;
extern unsigned int DAT_004ea16c;

extern "C" void relation_weapon_type_set__12classHIT_MANFi(void *, int);
extern "C" void Set_cloud_generator_batch__FUiUs(unsigned int,
                                                 unsigned short);
extern "C" void Set_snow__FUi(unsigned int);
extern "C" void get_pl_work_adr__13classWORK_MANFiPA4_f(void *, int, void *);
extern "C" int act_atr_check__12classACT_ATRFUcUcUcUc(void *, unsigned char,
                                                       unsigned char,
                                                       unsigned char,
                                                       unsigned char);

void area003_prog(classAREA *p, int a1)
{
    if (a1 == 0) {
        relation_weapon_type_set__12classHIT_MANFi(&DAT_004b1c08, 1);
        Set_cloud_generator_batch__FUiUs(1, 5632);
        Set_snow__FUi(0);
        return;
    }
    get_pl_work_adr__13classWORK_MANFiPA4_f(DAT_004e69e0, 0, 0);
    if (act_atr_check__12classACT_ATRFUcUcUcUc(DAT_004e8080, 1, 5, 0,
                                               255) != 0) {
        return;
    }
    if (act_atr_check__12classACT_ATRFUcUcUcUc(DAT_004e8080, 1, 5, 1,
                                               255) == 0) {
        return;
    }
    DAT_004be2f8 = 0;
    DAT_004be2fa = 2;
    DAT_004ea16c |= 0x800;
}
