// Recovered from area05f.cpp: area05f_prog at 0x40b7e0, 500 bytes.
// small clean C

// area05f_prog at 0x40b7e0, 500 bytes. Recovered from area05f.cpp.
// Scene 0 only: with rno 0, set the fog, glare and lens-flare effects;
// otherwise blend them between frames 650 and 918 by the frame counter, and
// apply the gp-relative frame table to the lens-flare effects.

#ifndef RECOVERED_AREA05F_PROG_CPP
#define RECOVERED_AREA05F_PROG_CPP

enum SCREFC_ID {
    SCREFC_ID_0 = 0,
    SCREFC_ID_FOG = 5,
    SCREFC_ID_GLARE = 13,
    SCREFC_ID_LENS = 14,
    SCREFC_ID_MAX = 255
};

class SCREFC_HDR {
public:
    unsigned char id;
    unsigned char displv;
    unsigned char pri;
    unsigned char active;
};

class classAREA;

class classSAVEDATA {
public:
    unsigned short get_scene_no(unsigned short);
};

class classSCREFC {
public:
    SCREFC_HDR *get_effect(SCREFC_ID id, SCREFC_HDR *pPrev);
};

struct AREA05F_TBL {
    unsigned short frame;
    unsigned char pri;
    unsigned char active;
};

extern classSAVEDATA DAT_00551c00;
extern classSCREFC DAT_00547280;
extern unsigned int DAT_004be2e8;
extern unsigned int DAT_0053e320;
extern AREA05F_TBL DAT_004b1b30[] __attribute__((section(".sdata")));
extern SCREFC_HDR DAT_0056a320, DAT_0056a3c0, DAT_0056a460, DAT_0056a4f0,
    DAT_0056a580, DAT_0056a730;

unsigned char area05f_set_screfc(SCREFC_HDR *, SCREFC_HDR *, SCREFC_ID);
unsigned char area05f_hokan_screfc(SCREFC_HDR *, SCREFC_HDR *, SCREFC_ID,
                                   unsigned short, unsigned short,
                                   unsigned short);

void area05f_prog(classAREA *pArea, int rno)
{
    if (rno == 0) {
        switch (DAT_00551c00.get_scene_no((unsigned short)DAT_004be2e8)) {
        case 0:
            area05f_set_screfc(&DAT_0056a320, &DAT_0056a3c0, SCREFC_ID_FOG);
            area05f_set_screfc(&DAT_0056a460, &DAT_0056a4f0, SCREFC_ID_GLARE);
            area05f_set_screfc(&DAT_0056a580, &DAT_0056a730, SCREFC_ID_LENS);
            break;
        case 1:
            break;
        }
    } else {
        switch (DAT_00551c00.get_scene_no((unsigned short)DAT_004be2e8)) {
        case 0: {
            unsigned short now = (unsigned short)DAT_0053e320;
            area05f_hokan_screfc(&DAT_0056a320, &DAT_0056a3c0, SCREFC_ID_FOG, 650, 918, now);
            area05f_hokan_screfc(&DAT_0056a460, &DAT_0056a4f0, SCREFC_ID_GLARE, 650, 918, now);
            area05f_hokan_screfc(&DAT_0056a580, &DAT_0056a730, SCREFC_ID_LENS, 650, 918, now);
            for (int i = 0; i < 2; i++) {
                if (now == DAT_004b1b30[i].frame) {
                    unsigned char active = DAT_004b1b30[i].active;
                    unsigned char pri = DAT_004b1b30[i].pri;
                    unsigned char done = 0;
                    SCREFC_HDR *p = 0;
                    do {
                        p = DAT_00547280.get_effect(SCREFC_ID_LENS, p);
                        if (!p) {
                            break;
                        }
                        if (p->pri == pri) {
                            p->active = active;
                            done = 1;
                        }
                    } while (!done);
                }
            }
            break;
        }
        case 1:
            break;
        }
    }
}

#endif
