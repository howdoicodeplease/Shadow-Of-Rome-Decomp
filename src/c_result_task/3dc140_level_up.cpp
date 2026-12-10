// Recovered from c_result_task.cpp: level_up at 0x3dc140, 764 bytes.

#ifndef RECOVERED_LEVEL_UP_CPP
#define RECOVERED_LEVEL_UP_CPP

class classANM_SPR {
public:
    int work_set(int, unsigned int, int, int, int, int, unsigned int, int, int);
    void work_kill(int);
};

class classMESSAGE {
public:
    int queue(short, unsigned char, unsigned int);
};

class classSAVEDATA {
public:
    void pl_change(unsigned char, unsigned char);
};

class classBGM_TASK {
public:
    void bgm_play_start(unsigned char, unsigned char, unsigned short, float, unsigned short, char *);
};

extern classMESSAGE DAT_004f0830;
extern classSAVEDATA DAT_00551c00;
extern classBGM_TASK DAT_00555680;
extern unsigned int DAT_0055223c;
extern unsigned int DAT_0055141c;
extern int DAT_00552664;
extern unsigned short DAT_004be338;
extern short DAT_004f5742;
extern unsigned char DAT_005556b1;
extern unsigned char DAT_005528c1;
extern unsigned char DAT_004be318;
extern unsigned char DAT_00551404;
extern unsigned char DAT_0055140f;

class classRESULT_TASK {
public:
    unsigned char m0;
    unsigned char m1;
    unsigned char m2;
    unsigned char m3;
    char pad4[0x10 - 0x4];
    classANM_SPR *mpSpr;
    char pad14[0xc0 - 0x14];
    int mc0;
    int mc4;
    char padc8[0x12e - 0xc8];
    unsigned char m12e;
    void level_up();
};

void classRESULT_TASK::level_up()
{
    int code;
    int score = DAT_00552664;

    switch (m3) {
    case 0:
        if ((short)DAT_005556b1 == 0) {
            if (DAT_005528c1 || DAT_004be318) {
                m2++;
                m3 = 0;
            } else {
                m3++;
            }
        }
        break;
    case 1:
        code = 0;
        if (!(DAT_0055223c & 0x4000)) {
            if (score >= 300000) {
                code = 688;
                DAT_0055223c |= 0x4000;
                DAT_0055141c |= 0x800000;
                mc4 = 0;
                mc0 = mpSpr->work_set(8, 0, 0, 0, 5, 1, 0x80808080, 256, 256);
                m12e = 8;
                if (DAT_004be338 == 0) DAT_00551c00.pl_change(4, 0);
            }
        } else if (!(DAT_0055223c & 0x10000) && score >= 800000) {
            code = 690;
            DAT_0055223c |= 0x10000;
            DAT_0055141c |= 0x1000000;
            mc4 = 1;
            mc0 = mpSpr->work_set(9, 0, 0, 0, 5, 1, 0x80808080, 256, 256);
            m12e = 8;
            if (DAT_004be338 == 0 || DAT_004be338 == 4) DAT_00551c00.pl_change(5, 0);
        }
        if (code == 0) {
            m2++;
            m3 = 0;
        } else {
            DAT_00555680.bgm_play_start(1, 0, 267, 0.0f, 0x9000, 0);
            DAT_004f0830.queue(code, DAT_0055140f ? 3 : 0, (DAT_00551404 != 1 ? 0x99 : 0x88) | 0xc00);
            m3++;
        }
        break;
    case 2:
        if (DAT_004f5742 == 0) {
            if (m12e & 8) mpSpr->work_kill(mc0);
            m3 = 0;
        }
        break;
    }
}

#endif
