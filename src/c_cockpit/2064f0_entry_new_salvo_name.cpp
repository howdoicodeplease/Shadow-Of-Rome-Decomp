// Recovered from c_cockpit.cpp: entry_new_salvo_name at 0x2064f0, 4000 bytes.
// big10 clean C

#ifndef RECOVERED_ENTRY_NEW_SALVO_NAME_CPP
#define RECOVERED_ENTRY_NEW_SALVO_NAME_CPP

// classCOCKPIT::entry_new_salvo_name at 0x2064f0 (c_cockpit.cpp)

#include "include/vu0.h"

class classANM_SPR;

class classCOCKPIT {
public:
    unsigned char _pad_0[0x4436];
    unsigned short mSalvo_no;           // +0x4436
    int mSalvo_name_disp_timer;         // +0x4438
    int _pad_443c;
    int mA_salvo_name_disp_timer;       // +0x4440
    int _pad_4444[2];
    int mA_count;                       // +0x444c
    unsigned char entry_new_salvo_name(unsigned char salvo_id, unsigned char disp_mode);
};

extern unsigned char DAT_00503a80[2];
extern int DAT_00502a04;
extern unsigned int DAT_004ea170;

extern unsigned char alpha __attribute__((section(".sdata")));
extern unsigned char alpha_add __attribute__((section(".sdata")));
extern unsigned char disp_timer __attribute__((section(".sdata")));
extern unsigned short hosei_x __attribute__((section(".sdata")));
extern unsigned short hosei_y __attribute__((section(".sdata")));
extern unsigned short hosei_mag __attribute__((section(".sdata")));
extern unsigned short salvo_disp_timer __attribute__((section(".sdata")));
extern unsigned short mag_add __attribute__((section(".sdata")));
extern unsigned char a_alpha __attribute__((section(".sdata")));
extern unsigned char a_alpha_add __attribute__((section(".sdata")));
extern unsigned char a_disp_timer __attribute__((section(".sdata")));
extern unsigned short a_hosei_x __attribute__((section(".sdata")));
extern unsigned short a_hosei_y __attribute__((section(".sdata")));
extern unsigned short a_hosei_mag __attribute__((section(".sdata")));
extern unsigned short a_salvo_disp_timer __attribute__((section(".sdata")));
extern unsigned short a_mag_add __attribute__((section(".sdata")));

extern "C" int get_spr_gp_size(classANM_SPR *, int *, unsigned int, unsigned int, int);
extern "C" int spr_gp_disp(classANM_SPR *, unsigned int, unsigned int, int, int, int, int, unsigned int, int, int, unsigned short);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

#define PAUSE (DAT_004ea170 & 0x8000)
#define DISP(x, y, mag) spr_gp_disp((classANM_SPR *)&DAT_00502a04, salvo_id, 20, (x) << 4, (y) << 5, 0xfffff9, 2, (*palpha << 24) | rgb, mag, mag, 0)

unsigned char classCOCKPIT::entry_new_salvo_name(unsigned char salvo_id, unsigned char disp_mode)
{
    sceVu0IVECTOR moji_size;
    unsigned char wait_disp_timer;
    unsigned int rgb;
    unsigned char * palpha;
    unsigned char * palpha_add;
    unsigned char * pdisp_timer;
    unsigned short * phosei_x;
    unsigned short * phosei_y;
    unsigned short * phosei_mag;
    unsigned short * psalvo_disp_timer;
    unsigned short * pmag_add;
    int * salvo_name_disp_timer;
    unsigned char * rno;
    unsigned char pos_y0;
    unsigned char pos_y1;
    unsigned int def_mag;

    switch (disp_mode) {
    case 0:
        rno = &DAT_00503a80[0];
        palpha = &alpha;
        palpha_add = &alpha_add;
        pmag_add = &mag_add;
        pdisp_timer = &disp_timer;
        pos_y0 = 112;
        psalvo_disp_timer = &salvo_disp_timer;
        pos_y1 = 224;
        def_mag = 224;
        phosei_x = &hosei_x;
        phosei_y = &hosei_y;
        phosei_mag = &hosei_mag;
        salvo_name_disp_timer = &mSalvo_name_disp_timer;
        wait_disp_timer = 100;
        if (mSalvo_no - 81 <= 1U || mSalvo_no == 153) {
            rgb = 0x4040c0;
        } else {
            rgb = 0x2050e0;
        }
        break;
    case 1:
        rno = &DAT_00503a80[1];
        palpha = &a_alpha;
        palpha_add = &a_alpha_add;
        pmag_add = &a_mag_add;
        pdisp_timer = &a_disp_timer;
        rgb = 0x20e0e0;
        psalvo_disp_timer = &a_salvo_disp_timer;
        pos_y1 = 224;
        pos_y0 = 0;
        phosei_x = &a_hosei_x;
        phosei_y = &a_hosei_y;
        salvo_name_disp_timer = &mA_salvo_name_disp_timer;
        def_mag = mA_count / 12 + 128;
        phosei_mag = &a_hosei_mag;
        if (def_mag > 448) {
            def_mag = 448;
        }
        wait_disp_timer = mA_count / 25 + 10;
        if (wait_disp_timer > 100) {
            wait_disp_timer = 100;
        }
        break;
    default:
        return 0;
    }

    switch (*rno) {
    case 0:
        *palpha = 64;
        *phosei_x = 0;
        *phosei_y = 0;
        get_spr_gp_size((classANM_SPR *)&DAT_00502a04, moji_size, salvo_id, 0, -1);
        moji_size[2] = moji_size[2] * def_mag >> 8;
        DISP(*phosei_x - moji_size[2], pos_y0 + *phosei_y, def_mag);
        DISP(512 - *phosei_x, pos_y0 + *phosei_y, def_mag);
        DISP(*phosei_x - moji_size[2], pos_y1 - *phosei_y, def_mag);
        DISP(512 - *phosei_x, pos_y1 - *phosei_y, def_mag);
        if (!PAUSE) {
            (*rno)++;
        }
        break;
    case 1:
        if (!PAUSE) {
            *phosei_x += 18;
            *phosei_y += 4;
        }
        get_spr_gp_size((classANM_SPR *)&DAT_00502a04, moji_size, salvo_id, 0, -1);
        moji_size[2] = moji_size[2] * def_mag >> 8;
        if (*phosei_x - moji_size[2] >= 256 - moji_size[2] / 2) {
            *phosei_x = moji_size[2] / 2 + 256;
        }
        if (*phosei_y >= moji_size[3] / 2 + 56) {
            *phosei_y = moji_size[3] / 2 + 56;
            if (!PAUSE) {
                *rno = 20;
            }
        }
        DISP(*phosei_x - moji_size[2], pos_y0 + *phosei_y, def_mag);
        DISP(512 - *phosei_x, pos_y0 + *phosei_y, def_mag);
        DISP(*phosei_x - moji_size[2], pos_y1 - *phosei_y, def_mag);
        DISP(512 - *phosei_x, pos_y1 - *phosei_y, def_mag);
        break;
    case 10:
        *palpha = 64;
        *phosei_x = 0;
        get_spr_gp_size((classANM_SPR *)&DAT_00502a04, moji_size, salvo_id, 0, -1);
        moji_size[2] = moji_size[2] * def_mag >> 8;
        DISP(*phosei_x - moji_size[2], pos_y0 + (pos_y1 - pos_y0) / 2, def_mag);
        DISP(512 - *phosei_x, pos_y0 + (pos_y1 - pos_y0) / 2, def_mag);
        if (!PAUSE) {
            (*rno)++;
        }
        break;
    case 11:
        if (!PAUSE) {
            *phosei_x += 16;
        }
        get_spr_gp_size((classANM_SPR *)&DAT_00502a04, moji_size, salvo_id, 0, -1);
        moji_size[2] = moji_size[2] * def_mag >> 8;
        if (*phosei_x - moji_size[2] >= 256 - moji_size[2] / 2) {
            *phosei_x = moji_size[2] / 2 + 256;
            if (!PAUSE) {
                *rno = 20;
            }
        }
        DISP(*phosei_x - moji_size[2], pos_y0 + (pos_y1 - pos_y0) / 2, def_mag);
        DISP(512 - *phosei_x, pos_y0 + (pos_y1 - pos_y0) / 2, def_mag);
        break;
    case 20:
        *palpha = 64;
        *palpha_add = 0;
        *phosei_mag = def_mag;
        *pmag_add = 0;
        *pdisp_timer = 0;
        *rno = 21;
    case 21:
        if (!PAUSE) {
            *phosei_mag += *pmag_add;
            if (*phosei_mag >= 320) {
                *phosei_mag = 320;
            }
            (*pdisp_timer)++;
            if (*pdisp_timer > 15) {
                *pdisp_timer = 0;
                *palpha_add = 0;
                *rno = 22;
                if (disp_mode == 0) {
                    se_call(0x10000400, 0x8888, 0, 0, 0, 0);
                }
            } else if (*pmag_add <= 23) {
                *pmag_add += 1;
            } else if (*pmag_add <= 39) {
                *pmag_add += 2;
            } else {
                *pmag_add += 3;
            }
            *palpha += *palpha_add;
            if (*palpha > 128) {
                *palpha = 128;
            }
            if (*palpha_add <= 23) {
                *palpha_add += 1;
            } else if (*palpha_add <= 39) {
                *palpha_add += 2;
            } else {
                *palpha_add += 3;
            }
        }
        get_spr_gp_size((classANM_SPR *)&DAT_00502a04, moji_size, salvo_id, 0, -1);
        *phosei_x = (unsigned int)(moji_size[2] * (*phosei_mag / 256.0f) / 2.0f + 256.0f);
        DISP(512 - *phosei_x, pos_y0 + (pos_y1 - pos_y0) / 2, *phosei_mag);
        break;
    case 22:
        if (!PAUSE) {
            (*pdisp_timer)++;
            if (*pdisp_timer > wait_disp_timer) {
                *rno = 23;
                *palpha = 128;
                *palpha_add = 0;
                *psalvo_disp_timer = 0;
            }
        }
        get_spr_gp_size((classANM_SPR *)&DAT_00502a04, moji_size, salvo_id, 0, -1);
        *phosei_x = (unsigned int)(moji_size[2] * (*phosei_mag / 256.0f) / 2.0f + 256.0f);
        DISP(512 - *phosei_x, pos_y0 + (pos_y1 - pos_y0) / 2, *phosei_mag);
        break;
    case 23:
        if (!PAUSE) {
            *phosei_mag += *pmag_add;
            if (*pmag_add <= 7) {
                *pmag_add += 1;
            } else if (*pmag_add <= 23) {
                *pmag_add += 3;
            } else {
                *pmag_add += 5;
            }
            if (*palpha_add < *palpha) {
                *palpha -= *palpha_add;
                if (*palpha_add <= 63) {
                    *palpha_add += 1;
                } else if (*palpha_add <= 95) {
                    *palpha_add += 2;
                } else {
                    *palpha_add += 3;
                }
            } else {
                *palpha = 0;
            }
        }
        get_spr_gp_size((classANM_SPR *)&DAT_00502a04, moji_size, salvo_id, 0, -1);
        *phosei_x = (unsigned int)(moji_size[2] * (*phosei_mag / 256.0f) / 2.0f + 256.0f);
        DISP(512 - *phosei_x, pos_y0 + (pos_y1 - pos_y0) / 2, *phosei_mag);
        if (!PAUSE) {
            (*psalvo_disp_timer)++;
            if (*psalvo_disp_timer >= 120) {
                *salvo_name_disp_timer = 0;
                if (disp_mode == 0) {
                    mSalvo_no = 0xffff;
                }
                return 0;
            }
        }
        break;
    }
    return 1;
}

#endif
