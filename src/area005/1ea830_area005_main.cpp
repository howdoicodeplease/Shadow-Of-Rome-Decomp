// Recovered from area005.cpp: area005_main at 0x1ea830, 580 bytes.
// area005_main; sinf sums, cnt=1 inside the if

#ifndef RECOVERED_AREA005_MAIN_CPP
#define RECOVERED_AREA005_MAIN_CPP

#include "include/vu0.h"

class classAUDIENCE {
public:
    int move(void);
    int work_cnt_get(unsigned char a, unsigned char b, unsigned char c);
};

class classAREA {
public:
    unsigned char _pad_0[8];
    short mTimer; // +0x8
};

extern classAUDIENCE DAT_004fe920;
extern unsigned int DAT_004ea1a0;

int area005_scenario_move(void);
extern "C" float sinf(float);

void area005_main(classAREA *pArea)
{
    int cnt;
    int a;
    int b;
    int c;
    int d;

    area005_scenario_move();
    DAT_004fe920.move();
    if (!(DAT_004ea1a0 & 0x4000000)) {
        cnt = 1;
        cnt += DAT_004fe920.work_cnt_get(1, 2, 255);
        cnt += DAT_004fe920.work_cnt_get(1, 1, 255);
        a = 0;
        b = 0;
        c = 0;
        d = 0;
        while (cnt > 0) {
            pArea->mTimer++;
            a += (int)(sinf(3.1415927f * (float)(pArea->mTimer << 4) / 2048.0f) * 5.0f);
            b += (int)(sinf(3.1415927f * (float)(pArea->mTimer << 5) / 2048.0f) * 15.0f);
            c += (int)(sinf(3.1415927f * (float)(pArea->mTimer << 3) / 2048.0f) * 8.0f);
            d += (int)(sinf(3.1415927f * (float)(pArea->mTimer << 6) / 2048.0f) * 30.0f);
            cnt--;
        }
    }
}

#endif
