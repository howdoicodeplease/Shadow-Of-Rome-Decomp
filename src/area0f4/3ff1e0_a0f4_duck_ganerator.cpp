// Recovered from area0f4.cpp: a0f4_duck_ganerator at 0x3ff1e0, 824 bytes.
// area0f4 duck spawner

// Recovered from area0f4.cpp: a0f4_duck_ganerator at 0x3ff1e0, 824 bytes.
// Spawns the ducks of area 0f4. In idle mode a timer (120 less 10 per wave,
// at least 30 frames) counts down; then, if fewer ducks live than the wave
// allows (wave / 3 + 4, at most 10), a duck is spawned, and with two or more
// missing the burst mode starts. In burst mode a duck is spawned every few
// frames until the wave is full. A duck starts at a random course of the
// quarter of the arena away from the player (any of eight courses when the
// player is near the centre), 1000 above the course node. Returns 1 when a
// duck was spawned.

#ifndef RECOVERED_A0F4_DUCK_GANERATOR_CPP
#define RECOVERED_A0F4_DUCK_GANERATOR_CPP

#include "include/vu0.h"

class classAREA;
class classENEMY_MAN;
class classENEMY_PLOT;
struct ENEMY_SET_INFO;

struct EMPLOT_EMR_COURSE_WORK;
struct EMPLOT_EMR_NODE_WORK {
    char pad0[0x20];
    sceVu0FVECTOR mPos;             // +0x20
};

class classPLAYER {
public:
    char pad0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
};

extern int DAT_004b205c __attribute__((section(".sdata")));    // burst mode
extern int DAT_004b2058 __attribute__((section(".sdata")));    // idle timer
extern int DAT_004b2064 __attribute__((section(".sdata")));    // wave
extern int DAT_004b2068 __attribute__((section(".sdata")));    // ducks allowed
extern int DAT_004b2060 __attribute__((section(".sdata")));    // burst timer
extern signed char DAT_004b1ad8[] __attribute__((section(".sdata")));
extern signed char DAT_004b1ae0[] __attribute__((section(".sdata")));
extern signed char DAT_004b1ae8[] __attribute__((section(".sdata")));
extern signed char DAT_004b1af0[] __attribute__((section(".sdata")));
extern classPLAYER *DAT_004e6e60;
extern float center_pos[4];
extern classENEMY_MAN DAT_004e7ce0;
extern signed char DAT_00495630[];
extern ENEMY_SET_INFO DAT_004955a0;
extern classENEMY_PLOT DAT_00556a10;
extern short DAT_00495650[];
extern unsigned int DAT_004ec270;

#define RAND_STEP() \
    (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

extern "C" int live_num_get(classENEMY_MAN *, int);
extern "C" EMPLOT_EMR_COURSE_WORK *course_work_get_id(classENEMY_PLOT *, int);
extern "C" EMPLOT_EMR_NODE_WORK *node_work_get_id(classENEMY_PLOT *, EMPLOT_EMR_COURSE_WORK *, int);
extern "C" void *character_set(classENEMY_MAN *, int, ENEMY_SET_INFO *, float *, int, int, int);
extern "C" float sqrtf(float);

int a0f4_duck_ganerator(classAREA *pArea)
{
    classPLAYER *pPl = DAT_004e6e60;
    signed char *pTbl;
    int n;
    EMPLOT_EMR_COURSE_WORK *pCourse;
    EMPLOT_EMR_NODE_WORK *pNode;
    sceVu0FVECTOR pos;

    if (DAT_004b205c == 0) {
        if (--DAT_004b2058 > 0) {
            return 0;
        }
        DAT_004b2058 = 120 - DAT_004b2064 * 10;
        if (DAT_004b2058 < 30) {
            DAT_004b2058 = 30;
        }
        DAT_004b2068 = DAT_004b2064 / 3 + 4;
        if (DAT_004b2068 > 10) {
            DAT_004b2068 = 10;
        }
        if (live_num_get(&DAT_004e7ce0, 1) >= DAT_004b2068) {
            return 0;
        }
        if (DAT_004b2068 - live_num_get(&DAT_004e7ce0, 1) > 1) {
            DAT_004b205c = 1;
            DAT_004b2060 = 1;
        }
        DAT_004b2064++;
    } else {
        if (--DAT_004b2060 > 0) {
            return 0;
        }
        if (live_num_get(&DAT_004e7ce0, 1) >= DAT_004b2068) {
            DAT_004b205c = 0;
            return 0;
        }
    }
    if (sqrtf((center_pos[0] - pPl->mPos[0]) * (center_pos[0] - pPl->mPos[0]) +
              (center_pos[2] - pPl->mPos[2]) * (center_pos[2] - pPl->mPos[2])) < 200.0f) {
        pTbl = DAT_00495630;
    } else if (!(pPl->mPos[0] < center_pos[0])) {
        if (!(pPl->mPos[2] < center_pos[2])) {
            pTbl = DAT_004b1ad8;
        } else {
            pTbl = DAT_004b1ae0;
        }
    } else {
        if (!(pPl->mPos[2] < center_pos[2])) {
            pTbl = DAT_004b1ae8;
        } else {
            pTbl = DAT_004b1af0;
        }
    }
    n = pTbl[0];
    pCourse = course_work_get_id(&DAT_00556a10, pTbl[1 + (int)(RAND_STEP() % n)]);
    if (pCourse) {
        pNode = node_work_get_id(&DAT_00556a10, pCourse, 0);
        if (pNode) {
            sceVu0CopyVector(pos, pNode->mPos);
            pos[1] = 1000.0f;
        }
    }
    character_set(&DAT_004e7ce0, 0, &DAT_004955a0, pos, (RAND_STEP() & 0xf) << 8, -1, 0);
    DAT_004b2060 = DAT_00495650[RAND_STEP() & 0xf];
    return 1;
}

#endif
