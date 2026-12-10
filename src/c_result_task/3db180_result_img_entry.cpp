// Recovered from c_result_task.cpp: result_img_entry at 0x3db180, 1336 bytes.

#ifndef RECOVERED_RESULT_IMG_ENTRY_CPP
#define RECOVERED_RESULT_IMG_ENTRY_CPP

class classANM_SPR {
public:
    int work_trans(int);
};

class classMESSAGE {
public:
    short mess_print(unsigned short, unsigned char, short, short, unsigned int, unsigned int, unsigned char);
};

class classAUDIENCE {
public:
    int salvo_area_check(unsigned short, unsigned char);
};

class classPRIM_OT {
public:
    void entry(void *, unsigned int);
};

struct SALVO_TBL {
    unsigned short m0;
    char pad2[6];
};

extern "C" int spr_gp_disp(classANM_SPR *, unsigned int, unsigned int, int, int, int, int, unsigned int, int, int, unsigned short);
extern "C" short Num_print(int, short, short, unsigned int, unsigned int, unsigned char);

extern classMESSAGE DAT_004f0830;
extern classPRIM_OT DAT_004f07f0;
extern classAUDIENCE DAT_004fe920;
extern SALVO_TBL DAT_0046efe0[];
extern unsigned int *DAT_004ecd3c;
extern unsigned char DAT_004be2fe;
extern unsigned char DAT_00551404;
extern unsigned char DAT_0055140f;
extern signed char DAT_00552656;

class classRESULT_TASK {
public:
    char pad0[0x10];
    classANM_SPR *mpSpr;
    char pad14[0xb0 - 0x14];
    int mb0;
    char padb4[4];
    int mb8;
    char padbc[0xd0 - 0xbc];
    short md0;
    char padd2[0x129 - 0xd2];
    unsigned char m129;
    char pad12a[0x12d - 0x12a];
    unsigned char m12d;
    unsigned char m12e;

    void salvo_paper_entry();
    void result_img_entry();
};

void classRESULT_TASK::result_img_entry()
{
    unsigned int *p;
    int y = 65;

    mpSpr->work_trans(-1);
    if (m12e & 1) {
        if (m12e & 0x20) {
            int i;
            for (i = 4; i > 1; i--) {
                int n = DAT_004fe920.salvo_area_check(DAT_0046efe0[DAT_004be2fe].m0, i);
                if (n != -1) {
                    Num_print(n, md0 - 3, y, (DAT_00551404 != 1 ? 0x99 : 0x88) | 0xc00, 13, m12d);
                }
                y += 28;
            }
            spr_gp_disp(mpSpr, 7, 4, md0, 107, 12, 1, m12d * 0x2000000 + 0x808080, 256, 256, 0);
        }
        DAT_004f0830.mess_print(DAT_004be2fe + 300, DAT_0055140f ? 4 : 1, 184, 87,
                                (DAT_00551404 != 1 ? 0x99 : 0x88) | 0x2002c00, 4, 64);
        if (DAT_004be2fe < 34) {
            DAT_004f0830.mess_print(686, DAT_0055140f ? 3 : 0, 230, 392, (DAT_00551404 != 1 ? 0x99 : 0x88) | 0xc00, 4, 64);
            DAT_004f0830.mess_print(683, DAT_0055140f ? 3 : 0, 353, 392, (DAT_00551404 != 1 ? 0x99 : 0x88) | 0xc00, 4, 64);
        } else {
            DAT_004f0830.mess_print(683, DAT_0055140f ? 3 : 0, 291, 392, (DAT_00551404 != 1 ? 0x99 : 0x88) | 0xc00, 4, 64);
        }
        if (DAT_004be2fe < 34 && (m12e & 2)) {
            Num_print(mb0, 200, 389, (DAT_00551404 != 1 ? 0x9b : 0x8a) | 0x260c00, 4, 64);
        }
        salvo_paper_entry();
        if (m12e & 4) {
            int size = mb8;
            spr_gp_disp(mpSpr, 4 - (DAT_00552656 - 2), 4, 388, 84, 5, 1,
                        (128 - ((size - 256) * 128 >> 8)) * 0x1000000 + 0x808080, size, size, 0);
        }
        if (m129 > 1) {
            spr_gp_disp(mpSpr, 12, 0, 0, 0, 3, 1, 0x80808080, 256, 256, 0);
            spr_gp_disp(mpSpr, 13, 0, 0, 0, 3, 1, 0x80808080, 256, 256, 0);
            spr_gp_disp(mpSpr, 15, 0, 0, 0, 3, 1, 0x80808080, 256, 256, 0);
            spr_gp_disp(mpSpr, 16, 0, 0, 0, 3, 1, 0x80808080, 256, 256, 0);
        }
        spr_gp_disp(mpSpr, 14, 0, 0, 0, 3, 1, 0x80808080, 256, 256, 0);
        spr_gp_disp(mpSpr, 0, 0, 0, 0, 2, 1, 0x80808080, 256, 256, 0);
    }
    p = DAT_004ecd3c;
    p[0] = 0x80000000;
    p[1] = 0x18180006;
    p[2] = 0x80000000;
    p[4] = 0x79007000;
    p[5] = 1;
    p[6] = 0x1c002000;
    DAT_004f07f0.entry(p, 0);
    DAT_004ecd3c = p + 8;
}

#endif
