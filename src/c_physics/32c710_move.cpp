// Recovered from c_physics.cpp: move at 0x32c710, 1288 bytes.
// physics joint step with wall collision

#ifndef RECOVERED_MOVE_CPP
#define RECOVERED_MOVE_CPP

// Recovered from c_physics.cpp: classPHYSICS::move at 0x32c710, 1288 bytes.
// classPHYSICS::move: steps the physics joints. Joints asking for it are
// reset first. Unless physics is paused, each active joint's collision
// points are moved by its rigid body and tested against the scene: a point
// that went through a wall is pushed back out and the body bounces off the
// wall. Gravity and the step are applied, and a joint that stays nearly
// still for 120 frames stops. Then every active joint's matrix is updated.

#ifndef RECOVERED_CLASSPHYSICS_MOVE_CPP
#define RECOVERED_CLASSPHYSICS_MOVE_CPP

#include "include/vu0.h"

class classADJ_SCR_MAN;

struct PHYSICS_JNT {
    unsigned char enable;              // +0x0
    unsigned char stop;                // +0x1
    unsigned char stop_cnt;            // +0x2
    unsigned char init_req;            // +0x3
    unsigned char _pad_4[4];
    unsigned int line_flag;            // +0x8
    sceVu0FVECTOR *pCollision;         // +0xc
    unsigned char _pad_10[0x40 - 0x10];
    sceVu0FVECTOR speed;               // +0x40
    sceVu0FVECTOR rot_speed;           // +0x50
    sceVu0FVECTOR pos;                 // +0x60
    sceVu0FVECTOR *pIn_vertex;         // +0x70
    sceVu0FVECTOR *pOut_vertex;        // +0x74
    unsigned int work_num;             // +0x78
    int hit_power;                     // +0x7c
    sceVu0FVECTOR hit_pos;             // +0x80
    unsigned short hit_bit;            // +0x90
    unsigned short hit_flag;           // +0x92
    unsigned char _pad_94[0xa0 - 0x94];
};

struct _JNT_WK {
    unsigned char _pad_0[0x40];
    sceVu0FMATRIX mat;                 // +0x40
    unsigned char _pad_80[0xe0 - 0x80];
};

struct PHYSICS_DATA {
    unsigned char _pad_0[0x6a];
    unsigned short jnt_num;            // +0x6a
    unsigned char _pad_6c[0x80 - 0x6c];
    _JNT_WK *pJnt_work;                // +0x80
    unsigned char _pad_84[0x90 - 0x84];
    sceVu0FMATRIX *pMat;               // +0x90
    unsigned char _pad_94[0x164 - 0x94];
    sceVu0FMATRIX *pWmat;              // +0x164
};

class classRIGIDBODY {
public:
    unsigned char _pad_0[0x70];
    sceVu0FVECTOR speed;               // +0x70
    unsigned char _pad_80[0x10];
    sceVu0FVECTOR rot_speed;           // +0x90
    unsigned char _pad_a0[0x20];
    sceVu0FMATRIX mat;                 // +0xc0
    unsigned char _pad_100[0x10];

    void move(float dt);
    void add_gravity(void);
    void reflection_wall(float *point, float *world_normal, float e, float mue, float distance);
};

class classPHYSICS {
public:
    PHYSICS_DATA *pData;               // +0x0
    unsigned char _pad_4[8];
    PHYSICS_JNT *pJnt;                 // +0xc
    classRIGIDBODY *pRigid;            // +0x10
    void jnt_initialize(unsigned int jnt_no);
    void move(unsigned int);
};

extern sceVu0FMATRIX rigid_mat;
extern unsigned int DAT_004ea170;
extern classADJ_SCR_MAN DAT_004c8a60;

extern float Fpu_distance(float *, float *);
extern float Fpu_vector_length(float *);
extern int Adj_scr_line_check(classADJ_SCR_MAN *, unsigned int, float *, float *, void *, void *);

void classPHYSICS::move(unsigned int)
{
    unsigned int jnt;
    unsigned int work;
    PHYSICS_JNT *pJnt;
    unsigned int work_num;
    sceVu0FVECTOR *pCollision;
    sceVu0FVECTOR *pIn_vertex;
    sceVu0FVECTOR *pOut_vertex;
    sceVu0FVECTOR hit_pos;
    sceVu0FVECTOR hit_normal;
    sceVu0FVECTOR nrm;
    float distance;
    float speed_power;
    float wg_power;
    _JNT_WK *pJnt_work;

    for (jnt = 0; jnt < pData->jnt_num; jnt++) {
        PHYSICS_JNT *pJnt = &this->pJnt[jnt];
        if (pJnt->init_req) jnt_initialize(jnt);
    }
    if (!(DAT_004ea170 & 0x10000000)) {
        for (jnt = 0; jnt < pData->jnt_num; jnt++) {
            pJnt = &this->pJnt[jnt];
            pJnt->hit_flag = 0;
            if (pJnt->enable == 0) continue;
            if (pJnt->stop != 0) continue;
            sceVu0CopyMatrix(rigid_mat, pRigid[jnt].mat);
            sceVu0ScaleVectorXYZ(rigid_mat[3], rigid_mat[3], 100.0f);
            work_num = pJnt->work_num;
            pCollision = pJnt->pCollision;
            pIn_vertex = pJnt->pIn_vertex;
            pOut_vertex = pJnt->pOut_vertex;
            for (work = 0; work < work_num; work++) {
                sceVu0ApplyMatrix(pOut_vertex[work], rigid_mat, pCollision[work]);
            }
            pJnt->hit_bit <<= 1;
            for (work = 0; work < work_num; work++) {
                pOut_vertex[work][3] = 0.0f;
                if (Adj_scr_line_check(&DAT_004c8a60, pJnt->line_flag, pOut_vertex[work], pIn_vertex[work], hit_pos, hit_normal) != 0) {
                    distance = 0.01f + Fpu_distance(pOut_vertex[work], hit_pos);
                    sceVu0ScaleVector(nrm, hit_normal, distance);
                    sceVu0AddVector(pOut_vertex[work], hit_pos, nrm);
                    pJnt->hit_bit |= 1;
                    pJnt->hit_pos[0] = hit_pos[0];
                    pJnt->hit_pos[1] = hit_pos[1];
                    pJnt->hit_pos[2] = hit_pos[2];
                    pJnt->hit_pos[3] = 1.0f;
                    sceVu0ScaleVector(hit_pos, hit_pos, 0.01f);
                    pRigid[jnt].reflection_wall(hit_pos, hit_normal, 0.25f, 0.7f, 0.01f * distance);
                    pOut_vertex[work][3] = 1.0f;
                }
                Vu0CopyVectorMove(pIn_vertex[work], pOut_vertex[work]);
            }
            if ((pJnt->hit_bit & 3) == 1) {
                pJnt->hit_flag = 1;
                pJnt->hit_power++;
            }
            pRigid[jnt].add_gravity();
            pRigid[jnt].move(0.03f);
            speed_power = Fpu_vector_length(pRigid[jnt].speed);
            wg_power = Fpu_vector_length(pRigid[jnt].rot_speed);
            if (speed_power < 0.1f && wg_power < 0.01f) {
                if (++pJnt->stop_cnt > 120) pJnt->stop = 1;
            }
        }
    }
    for (jnt = 0; jnt < pData->jnt_num; jnt++) {
        PHYSICS_JNT *pJnt = &this->pJnt[jnt];
        if (pJnt->enable == 0) continue;
        pJnt_work = &pData->pJnt_work[jnt];
        Vu0CopyMatrixMove(pData->pMat[jnt], pRigid[jnt].mat);
        sceVu0ScaleVectorXYZ(pData->pMat[jnt][3], pData->pMat[jnt][3], 100.0f);
        sceVu0MulMatrix(pData->pWmat[jnt], pData->pMat[jnt], pJnt_work->mat);
    }
}

#endif

#endif
