// Recovered from area010.cpp: area010_prog at 0x244250, 3944 bytes.

#ifndef RECOVERED_AREA010_PROG_CPP
#define RECOVERED_AREA010_PROG_CPP

// area010_prog at 0x244250, 3944 bytes. Colosseum tutorial area 010 script.

#include "include/vu0.h"

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x382];
    short m382;                     // +0x382
};

class classAREA {
public:
    unsigned char m0;               // +0x0
    unsigned char _pad_1[2];
    unsigned char m3;               // +0x3
    unsigned char _pad_4[4];
    short m8;                       // +0x8
    unsigned char _pad_a[6];
    classOBJ_MODEL *mpModel;        // +0x10
    unsigned char _pad_14[0xc];
    unsigned char m20[0x10];        // +0x20
};

class classSCR {
public:
    void *mpModel;                  // +0x0
};

extern classSCR DAT_004c45c0;
extern unsigned char DAT_004c45d0[];
extern unsigned char DAT_00526f50[];
extern unsigned char DAT_004b0d78[] __attribute__((section(".sdata")));
extern unsigned char DAT_004b0d80 __attribute__((section(".sdata")));
extern unsigned int DAT_004ea16c;
extern short DAT_004be2e0;
struct GAME_FLAG {
    unsigned int mFlag[0xb5];       // +0x0
    unsigned char m2d4;             // +0x2d4
    unsigned char m2d5;             // +0x2d5
    unsigned char _pad_2d6[0x318 - 0x2d6];
    unsigned int m318;              // +0x318
};
extern GAME_FLAG DAT_00552230;
#define FLAG (DAT_00552230.mFlag)
#define DAT_00552548 (DAT_00552230.m318)
#define DAT_00552504 (DAT_00552230.m2d4)
#define DAT_00552505 (DAT_00552230.m2d5)
extern unsigned int DAT_0053e304;
extern unsigned char DAT_0055f830[];
extern unsigned char DAT_0055f8e7;
extern void *DAT_0055f8ec;
extern unsigned short DAT_0055f8f4;
extern unsigned char DAT_004fe920[];
extern unsigned char DAT_0055fd00[];
extern unsigned char DAT_00458ec0[];
extern unsigned char DAT_00458ef0[];
extern unsigned char DAT_00475fb0[];
extern unsigned char DAT_004e69e0[];
extern unsigned char DAT_005542c0[];
extern unsigned char DAT_00458e60[];
extern unsigned char DAT_00458e70[];
extern void *DAT_00458e80[];
extern unsigned char DAT_00550100[];
extern unsigned char DAT_00458e50[];
extern unsigned char DAT_004f0830[];
extern unsigned char DAT_00503b40[];
extern unsigned char DAT_00551c00[];
extern unsigned short DAT_00552b30;
extern unsigned short DAT_005528c4;
extern unsigned int DAT_004be564;
extern unsigned char DAT_004be2f8;
extern unsigned char DAT_004be2fa;
extern short DAT_00555698;

extern "C" void area_escape_disable__16classWORLD_ROUTEFiPUc(void *, int, unsigned char *);
extern "C" void Pl_anteroom_init(void);
extern "C" void col_init(void *);
extern "C" int aud_init(void *, int);
extern "C" int enable_check__16classSALVO_CHECKFv(void *);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" void Torch_SE_Controler_010__Fi(int);
extern "C" void area_init(void *, void *, int);
extern "C" void Pl_wep_set__FUcUcUc(unsigned char, unsigned char, unsigned char);
extern "C" void init__16classSALVO_CHECKFv(void *);
extern "C" classOBJ_MODEL *set_no_work_get__13classWORK_MANFiUi(void *, int, unsigned int);
extern "C" void NPC_Gauge_on__FUc(unsigned char);
extern "C" void Save_RestartData(void *);
extern "C" void em_append_info_reentry__14classCOLOSSEUMFP14EM_APPEND_INFO(void *, void *);
extern "C" void parts_disp_off__15classMODEL_BASEFi(void *, int);
extern "C" void *tex_init(void *, void *, void *);
extern "C" void tex_move(void *);
extern "C" int pl_appear_demo(void *);
extern "C" int msg_set(void *, short, unsigned char, unsigned int);
extern "C" int area010_message_sub(classAREA *, unsigned char, unsigned char, signed char);
extern "C" void area010_tutrial0(classAREA *);
extern "C" void area010_tutrial1(classAREA *);
extern "C" void area010_tutrial2(classAREA *);
extern "C" void area010_tutrial3(classAREA *);
extern "C" unsigned int fade_check__14classFADE_TASKFv(void *);
extern "C" int area_jump_req_set(classAREA *, unsigned char, unsigned short, unsigned char, unsigned char);
extern "C" int aud_reset(void *, int);
extern "C" int aud_move(void *);
extern "C" int col_move(void *, int);
extern "C" void pl_change(void *, unsigned char, unsigned char);

void area010_prog(classAREA *pArea, int rno)
{
    classSCR *pSw;
    unsigned char clear_check;

    pSw = &DAT_004c45c0;
    if (rno == 0) {
        *(unsigned __int128 *)&pArea->mpModel = 0;
        *(unsigned __int128 *)pArea->m20 = 0;
        area_escape_disable__16classWORLD_ROUTEFiPUc(DAT_00526f50, -1, DAT_004b0d78);
        Pl_anteroom_init();
        DAT_004ea16c &= ~8;
        switch (DAT_004be2e0) {
        case 2:
            FLAG[0] &= ~0x2000000;
            col_init(DAT_0055f830);
            aud_init(DAT_004fe920, 0);
            if (DAT_00552505 < 32) {
                DAT_00552504 = 0;
                DAT_00552505 = 32;
                FLAG[1] &= ~0x100000;
                FLAG[1] &= ~0x200000;
                FLAG[1] &= ~0x400000;
                FLAG[1] &= ~0x800000;
                FLAG[1] &= ~0x1000000;
                FLAG[1] &= ~0x2000000;
            } else if (DAT_00552505 == 32) {
                if (DAT_00552504 < 0) {
                    DAT_00552504 = 0;
                    FLAG[1] &= ~0x2000000;
                }
            }
            DAT_004b0d80 = 1;
            enable_check__16classSALVO_CHECKFv(DAT_0055fd00);
            se_call(0x200c00, 271, 0, 0, 0, 0);
            Torch_SE_Controler_010__Fi(rno);
            break;
        case 4:
            area_init(DAT_0055f830, DAT_00458ec0, 1);
            DAT_0055f8e7 = 0;
            DAT_0055f8f4 = 4;
            DAT_00552548 &= ~0x40;
            DAT_00552548 &= ~0x80;
            DAT_00552548 &= ~0x100;
            DAT_00552548 &= ~0x200;
            DAT_00552548 &= ~0x400;
            break;
        case 7:
            Pl_wep_set__FUcUcUc(0, 0, 3);
            FLAG[0] &= ~0x2000000;
            enable_check__16classSALVO_CHECKFv(DAT_0055fd00);
            DAT_004b0d80 = 1;
            break;
        case 9:
            area_init(DAT_0055f830, DAT_00458ec0, 1);
            Pl_wep_set__FUcUcUc(0, 0, 3);
            DAT_0055f8f4 = 0;
            DAT_0055f8e7 = 0;
            DAT_00552548 &= ~1;
            DAT_00552548 &= ~2;
            DAT_00552548 &= ~4;
            break;
        case 12:
            Pl_wep_set__FUcUcUc(0, 0, 0);
            Pl_wep_set__FUcUcUc(0, 1, 48);
            FLAG[0] &= ~0x2000000;
            enable_check__16classSALVO_CHECKFv(DAT_0055fd00);
            DAT_004b0d80 = 1;
            break;
        case 14:
            Pl_wep_set__FUcUcUc(0, 0, 0);
            Pl_wep_set__FUcUcUc(0, 1, 48);
            DAT_0055f8e7 = 0;
            DAT_0055f8ec = DAT_00475fb0;
            DAT_0055f8f4 = 1;
            DAT_00552548 &= ~8;
            DAT_00552548 &= ~0x20;
            break;
        case 17:
            Pl_wep_set__FUcUcUc(0, 0, 1);
            Pl_wep_set__FUcUcUc(0, 1, 48);
            DAT_004b0d80 = 1;
            break;
        case 19:
            aud_init(DAT_004fe920, 0);
            FLAG[0] |= 0x2000000;
            init__16classSALVO_CHECKFv(DAT_0055fd00);
            enable_check__16classSALVO_CHECKFv(DAT_0055fd00);
            Pl_wep_set__FUcUcUc(0, 0, 1);
            Pl_wep_set__FUcUcUc(0, 1, 48);
            DAT_0055f8e7 = 0;
            DAT_0055f8ec = DAT_00475fb0;
            DAT_0055f8f4 = 2;
            DAT_00552548 &= ~0x10;
            break;
        case 23:
            FLAG[0] &= ~0x2000000;
            enable_check__16classSALVO_CHECKFv(DAT_0055fd00);
            Pl_wep_set__FUcUcUc(0, 0, 21);
            pArea->mpModel = set_no_work_get__13classWORK_MANFiUi(DAT_004e69e0, 2, 0);
            DAT_0055f8e7 = 0;
            DAT_0055f8ec = DAT_00475fb0;
            DAT_0055f8f4 = 3;
            NPC_Gauge_on__FUc(16);
            if (DAT_00552505 == 32) {
                FLAG[1] |= 0x100000;
            }
            if (DAT_00552505 < 32) {
                DAT_00552505 = 32;
                DAT_00552504 = 1;
                FLAG[1] &= ~0x100000;
                FLAG[1] &= ~0x200000;
                FLAG[1] &= ~0x400000;
                FLAG[1] &= ~0x800000;
                FLAG[1] &= ~0x1000000;
                FLAG[1] &= ~0x2000000;
            } else if (DAT_00552505 == 32) {
                if (DAT_00552504 <= 0) {
                    DAT_00552504 = 1;
                    FLAG[1] &= ~0x2000000;
                }
            }
            break;
        case 3:
        case 5:
        case 6:
        case 8:
        case 10:
        case 11:
        case 13:
        case 15:
        case 16:
        case 18:
        case 20:
        case 21:
            DAT_0053e304 |= 0x8000;
            break;
        case 24:
            if (DAT_00552505 == 32) {
                FLAG[1] |= 0x800000;
            }
            break;
        case 25:
        case 26:
        case 27:
        case 28:
        case 29:
        case 30:
        case 31:
        case 32:
        case 33:
        case 34:
        case 35:
        case 36:
        case 37:
        case 38:
        case 39:
        case 40:
            Save_RestartData(DAT_005542c0);
            if (DAT_00458e60[(int)(DAT_004be2e0 - 25)] != 255) {
                Pl_wep_set__FUcUcUc(0, 0, DAT_00458e60[(int)(DAT_004be2e0 - 25)]);
            }
            if (DAT_00458e70[(int)(DAT_004be2e0 - 25)] != 255) {
                Pl_wep_set__FUcUcUc(0, 1, DAT_00458e70[(int)(DAT_004be2e0 - 25)]);
            }
            area_init(DAT_0055f830, DAT_00458ef0, 1);
            em_append_info_reentry__14classCOLOSSEUMFP14EM_APPEND_INFO(DAT_0055f830, DAT_00458e80[(int)(DAT_004be2e0 - 25)]);
            DAT_0055f8e7 = 0;
            DAT_0055f8f4 = DAT_004be2e0 - 25;
            break;
        }
        if (DAT_00552b30 >= 180 && DAT_00552b30 < 191) {
            parts_disp_off__15classMODEL_BASEFi(DAT_004c45d0, 1);
        } else {
            tex_init(DAT_00550100, pSw->mpModel, DAT_00458e50);
            tex_move(DAT_00550100);
        }
    } else {
        Torch_SE_Controler_010__Fi(rno);
        switch (DAT_004be2e0) {
        case 2:
            if (!pArea->m0) {
                if (!pl_appear_demo(DAT_0055f830)) return;
                pArea->m0++;
                col_init(DAT_0055f830);
            } else if (pArea->m0 == 1) {
                pArea->m0++;
                msg_set(DAT_004f0830, 29, 255, 0);
            } else {
                DAT_004ea16c |= 0x8000;
            }
            break;
        case 3:
            area010_message_sub(pArea, 30, 4, 0);
            break;
        case 5:
            area010_message_sub(pArea, 35, 7, 1);
            break;
        case 6:
            area010_message_sub(pArea, 36, 4, -1);
            break;
        case 4:
            area010_tutrial0(pArea);
            if (DAT_004b0d80 && (DAT_00552548 & 0x800)) {
                se_call(0x1470c00, 257, 0, 0, 0, 0);
                DAT_004b0d80 = 0;
            }
            break;
        case 41:
            if (!fade_check__14classFADE_TASKFv(DAT_00503b40)) {
                area_jump_req_set(pArea, 1, 16, 0, pArea->m3);
            }
            break;
        case 42:
            if (!fade_check__14classFADE_TASKFv(DAT_00503b40)) {
                DAT_004be2fa = 0;
                DAT_004be2f8 = 8;
                DAT_00555698 = 0;
                DAT_004ea16c |= 0x800;
            }
            break;
        case 7:
            if (!pArea->m0) {
                if (!pl_appear_demo(DAT_0055f830)) return;
                pArea->m0++;
                col_init(DAT_0055f830);
            } else if (pArea->m0 == 1) {
                pArea->m0++;
                msg_set(DAT_004f0830, 10, 255, 0);
            } else {
                DAT_004ea16c |= 0x8000;
            }
            break;
        case 8:
            area010_message_sub(pArea, 11, 9, 0);
            break;
        case 10:
            if (DAT_004be564 & 0x100) {
                area010_message_sub(pArea, 13, 17, 1);
            } else {
                area010_message_sub(pArea, 13, 12, 1);
            }
            break;
        case 11:
            area010_message_sub(pArea, 14, 9, -1);
            break;
        case 9:
            area010_tutrial1(pArea);
            if (DAT_004b0d80 && (DAT_00552548 & 1) && (DAT_00552548 & 2) && (DAT_00552548 & 4)) {
                se_call(0x1470c00, 257, 0, 0, 0, 0);
                DAT_004b0d80 = 0;
            }
            break;
        case 12:
            if (!pArea->m0) {
                pArea->m0++;
            } else if (pArea->m0 == 1) {
                pArea->m0++;
                msg_set(DAT_004f0830, 16, 255, 0);
            } else {
                DAT_004ea16c |= 0x8000;
            }
            break;
        case 13:
            area010_message_sub(pArea, 17, 14, 0);
            break;
        case 15:
            area010_message_sub(pArea, 20, 17, 1);
            break;
        case 16:
            area010_message_sub(pArea, 21, 14, -1);
            break;
        case 14:
            area010_tutrial2(pArea);
            if (DAT_004b0d80 && (DAT_00552548 & 8)) {
                se_call(0x1470c00, 257, 0, 0, 0, 0);
                DAT_004b0d80 = 0;
            }
            break;
        case 17:
            if (!pArea->m0) {
                pArea->m0++;
                aud_reset(DAT_004fe920, 0);
            } else if (pArea->m0 == 1) {
                pArea->m0++;
                msg_set(DAT_004f0830, 23, 255, 0);
            } else {
                DAT_004ea16c |= 0x8000;
            }
            break;
        case 18:
            area010_message_sub(pArea, 24, 19, 0);
            break;
        case 20:
            area010_message_sub(pArea, 27, 22, 1);
            break;
        case 21:
            area010_message_sub(pArea, 28, 19, -1);
            break;
        case 19:
            area010_tutrial3(pArea);
            if (DAT_004b0d80 && (DAT_00552548 & 0x10)) {
                se_call(0x1470c00, 257, 0, 0, 0, 0);
                DAT_004b0d80 = 0;
            }
            aud_move(DAT_004fe920);
            break;
        case 23:
            if (!pArea->m0) {
                pArea->m0++;
                pArea->m8 = 60;
            } else if (pArea->m8 != 0) {
                pArea->m8--;
            } else if (pArea->mpModel->m382 < 501) {
                area_jump_req_set(pArea, 5, 16, 0, 24);
            }
            break;
        case 25:
        case 26:
        case 27:
        case 28:
        case 29:
        case 30:
        case 31:
        case 32:
        case 33:
        case 34:
        case 35:
        case 36:
        case 37:
        case 38:
        case 39:
        case 40:
            if (col_move(DAT_0055f830, 0)) {
                DAT_005528c4 |= 1 << (DAT_004be2e0 - 25);
                pl_change(DAT_00551c00, 2, 0);
                area_jump_req_set(pArea, 1, 17, 0, 255);
            }
            break;
        }
        if (DAT_00552b30 < 180 || DAT_00552b30 > 190) {
            tex_move(DAT_00550100);
        }
    }
}

#endif
