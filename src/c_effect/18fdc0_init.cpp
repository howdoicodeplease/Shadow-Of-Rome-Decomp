// Recovered from c_effect.cpp: init at 0x18fdc0, 556 bytes.
// classEFC_SYS::init; mpMove_func_tbl static table fill

#ifndef RECOVERED_INIT_CPP
#define RECOVERED_INIT_CPP

#include "include/vu0.h"

class classEFFECT;

class classEFC_SYS_COMMON {
public:
    void init_common(void);
};

class classEFC_SYS : public classEFC_SYS_COMMON {
public:
    static void (*mpMove_func_tbl[])(classEFFECT *);
    void init(void);
};

void Efc00(classEFFECT *);
void Efc01(classEFFECT *);
void Efc02(classEFFECT *);
void Efc03(classEFFECT *);
void Efc05(classEFFECT *);
void Efc06(classEFFECT *);
void Efc07(classEFFECT *);
void Efc08(classEFFECT *);
void Efc09(classEFFECT *);
void Efc0c(classEFFECT *);
void Efc0d(classEFFECT *);
void Efc0e(classEFFECT *);
void Efc0f(classEFFECT *);
void Efc10(classEFFECT *);
void Efc11(classEFFECT *);
void Efc12(classEFFECT *);
void Efc13(classEFFECT *);
void Efc14(classEFFECT *);
void Efc15(classEFFECT *);
void Efc16(classEFFECT *);
void Efc17(classEFFECT *);
void Efc18(classEFFECT *);
void Efc19(classEFFECT *);
void Efc1a(classEFFECT *);
void Efc1b(classEFFECT *);
void Efc1c(classEFFECT *);
void Efc1d(classEFFECT *);
void Efc1e(classEFFECT *);
void Efc1f(classEFFECT *);
void Efc20(classEFFECT *);
void Efc21(classEFFECT *);
void Efc22(classEFFECT *);
void Efc23(classEFFECT *);

void classEFC_SYS::init(void)
{
    init_common();
    mpMove_func_tbl[0] = Efc00;
    mpMove_func_tbl[1] = Efc01;
    mpMove_func_tbl[2] = Efc02;
    mpMove_func_tbl[3] = Efc03;
    mpMove_func_tbl[5] = Efc05;
    mpMove_func_tbl[6] = Efc06;
    mpMove_func_tbl[7] = Efc07;
    mpMove_func_tbl[8] = Efc08;
    mpMove_func_tbl[9] = Efc09;
    mpMove_func_tbl[12] = Efc0c;
    mpMove_func_tbl[13] = Efc0d;
    mpMove_func_tbl[14] = Efc0e;
    mpMove_func_tbl[15] = Efc0f;
    mpMove_func_tbl[16] = Efc10;
    mpMove_func_tbl[17] = Efc11;
    mpMove_func_tbl[18] = Efc12;
    mpMove_func_tbl[19] = Efc13;
    mpMove_func_tbl[20] = Efc14;
    mpMove_func_tbl[21] = Efc15;
    mpMove_func_tbl[22] = Efc16;
    mpMove_func_tbl[23] = Efc17;
    mpMove_func_tbl[24] = Efc18;
    mpMove_func_tbl[25] = Efc19;
    mpMove_func_tbl[26] = Efc1a;
    mpMove_func_tbl[27] = Efc1b;
    mpMove_func_tbl[28] = Efc1c;
    mpMove_func_tbl[29] = Efc1d;
    mpMove_func_tbl[30] = Efc1e;
    mpMove_func_tbl[31] = Efc1f;
    mpMove_func_tbl[32] = Efc20;
    mpMove_func_tbl[33] = Efc21;
    mpMove_func_tbl[34] = Efc22;
    mpMove_func_tbl[35] = Efc23;
}

#endif
