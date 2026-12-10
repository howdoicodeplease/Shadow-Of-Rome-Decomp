// Recovered from pl_common.cpp: Pl_move_step_dir_adjust_move at 0x1590d0, 348 bytes.

// Pl_move_step_dir_adjust_move at 0x1590d0, 348 bytes.

#ifndef RECOVERED_PL_MOVE_STEP_DIR_ADJUST_MOVE_CPP
#define RECOVERED_PL_MOVE_STEP_DIR_ADJUST_MOVE_CPP

class classOBJ_MODEL;

class classPLAYER {
public:
    char pad0[0x90];
    float mPos[4];      // +0x90
    char pad1[0xb2 - 0xa0];
    short mDir;         // +0xb2
    char pad2[0x6bc - 0xb4];
    short m6bc;         // +0x6bc
    char pad3[0x6d8 - 0x6be];
    unsigned int m6d8;  // +0x6d8
    char pad4[0x6f0 - 0x6dc];
    float m6f0;         // +0x6f0
    float m6f4;         // +0x6f4
    float m6f8;         // +0x6f8
    char pad5[0x778 - 0x6fc];
    unsigned int m778;  // +0x778
    float m77c;         // +0x77c
};

extern "C" int Dir_diff_get(int, int);
extern "C" void Pos_set(classOBJ_MODEL *, float, float, float);
extern "C" float sqrtf(float);

#define ABS(x) ((x) < 0 ? -(x) : (x))
#define DIST_CALC(p)                                                     \
    sqrtf((p->m6f0 - p->mPos[0]) * (p->m6f0 - p->mPos[0]) +             \
          (p->m6f8 - p->mPos[2]) * (p->m6f8 - p->mPos[2]))

void Pl_move_step_dir_adjust_move(classPLAYER * pPl)
{
    float dist0;

    if (pPl->m6d8 != 0) {
        if (pPl->m778 != pPl->m6d8) {
            pPl->m778 = pPl->m6d8;
            pPl->m77c = DIST_CALC(pPl);
        }

        dist0 = pPl->m77c;
        pPl->m77c = DIST_CALC(pPl);

        int diff = ABS(Dir_diff_get(pPl->mDir, pPl->m6bc));
        if (diff >= 1024) {
            return;
        }

        float d = pPl->m77c - dist0;
        if (d <= -2.0f) {
            return;
        }
        if (d < 2.0f) {
            d = 2.0f;
        }
        if (d > 10.0f) {
            d = 10.0f;
        }
        Pos_set((classOBJ_MODEL *)pPl, 0.0f, 0.0f, d);
    } else {
        pPl->m778 = 0;
    }
}

#endif
