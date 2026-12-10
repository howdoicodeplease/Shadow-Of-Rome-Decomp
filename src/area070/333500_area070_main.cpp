// Recovered from area070.cpp: area070_main at 0x333500, 1064 bytes.
// Fable clean C

#ifndef RECOVERED_AREA070_MAIN_CPP
#define RECOVERED_AREA070_MAIN_CPP

// area070_main at 0x333500 (area070.cpp). Per-frame script of the anteroom
// 070: by game step, opens the scene (setting the scene number and the
// greeting message the first time), advances the step on the follow-up
// visits, and otherwise runs the room checks.

class classSAVEDATA;
class classMESSAGE;
class classAREA_JUMP;

class classAREA {
public:
    unsigned char mRno0;           // +0x0
};

extern classSAVEDATA DAT_00551c00;
extern classMESSAGE DAT_004f0830;
extern classAREA_JUMP DAT_004ea0d0;
extern short DAT_004be2e0;
extern unsigned short DAT_004be2e8;
extern unsigned int DAT_00552234;
extern unsigned int DAT_004ea16c;

extern "C" void set_scene_no(classSAVEDATA *, unsigned short, unsigned short);
extern "C" int set(classMESSAGE *, short, unsigned char, unsigned int);
extern "C" void area070_check_sub(classAREA *);
extern "C" void pl_change(classSAVEDATA *, unsigned char, unsigned char);
extern "C" int area_jump_req_set(classAREA_JUMP *, unsigned char, unsigned short, unsigned char, unsigned char);

#define STEP_ADVANCE(from, to) \
    r = pArea->mRno0; \
    if (r == 0) { \
        pArea->mRno0++; \
    } else if ((pArea->mRno0 & 0xff) == 1) { \
        if (DAT_004be2e0 == from) { \
            DAT_004be2e0 = to; \
            r = *(unsigned short *)&DAT_004be2e0; set_scene_no(&DAT_00551c00, DAT_004be2e8, r); \
            set(&DAT_004f0830, 20, 255, 0); \
        } \
        pArea->mRno0++; \
    } else if ((pArea->mRno0 & 0xff) == 2) { \
        area070_check_sub(pArea); \
    } \
    break;

void area070_main(classAREA *pArea)
{
    int r;

    switch (DAT_004be2e0) {
    case 1:
    case 2:
        if (pArea->mRno0 == 0) {
            pArea->mRno0++;
        } else if ((pArea->mRno0 & 0xff) == 1) {
            if (!(DAT_00552234 & 0x80000)) {
                set_scene_no(&DAT_00551c00, DAT_004be2e8, 2);
                DAT_00552234 |= 0x80000;
                set(&DAT_004f0830, 20, 255, 0);
            } else if (!(DAT_00552234 & 0x40000)) {
                DAT_00552234 |= 0x40000;
                set(&DAT_004f0830, 65, 255, 0);
            }
            pArea->mRno0++;
        } else {
            area070_check_sub(pArea);
        }
        break;
    case 6:
    case 7:
        STEP_ADVANCE(6, 7)
    case 9:
    case 10:
        STEP_ADVANCE(9, 10)
    case 11:
        pl_change(&DAT_00551c00, 16, 0);
        area_jump_req_set(&DAT_004ea0d0, 1, 32, 0, 2);
        break;
    case 12:
    case 13:
        STEP_ADVANCE(12, 13)
    case 15:
    case 16:
        STEP_ADVANCE(15, 16)
    case 17:
        DAT_004ea16c |= 0x8000;
        break;
    }
}

#endif
