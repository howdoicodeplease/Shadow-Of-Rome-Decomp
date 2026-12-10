// Recovered from c_physics.cpp: jnt_initialize at 0x32cc20, 524 bytes.
// reset joint rigid body and collision points

// Recovered from c_physics.cpp: classPHYSICS::jnt_initialize at 0x32cc20, 524 bytes.
// classPHYSICS::jnt_initialize: resets joint jnt_no. Its rigid body is placed
// from the joint's base matrix (the position scaled by 0.01), and the
// joint's collision points are moved by the body's resulting matrix (the
// position scaled back by 100). The joint's speeds go to the rigid body.

#ifndef RECOVERED_JNT_INITIALIZE_CPP
#define RECOVERED_JNT_INITIALIZE_CPP

#include "include/vu0.h"

struct PHYSICS_JNT {
    unsigned char m0;                  // +0x0
    unsigned char m1;                  // +0x1
    unsigned char m2;                  // +0x2
    unsigned char m3;                  // +0x3
    unsigned char _pad_4[8];
    sceVu0FVECTOR *pCollision;         // +0xc
    unsigned char _pad_10[0x40 - 0x10];
    sceVu0FVECTOR speed;               // +0x40
    sceVu0FVECTOR rot_speed;           // +0x50
    sceVu0FVECTOR pos;                 // +0x60
    sceVu0FVECTOR *pVertex;            // +0x70
    sceVu0FVECTOR *pVertex2;           // +0x74
    unsigned int work_num;             // +0x78
    unsigned char _pad_7c[0xa0 - 0x7c];
};

struct PHYSICS_DATA {
    unsigned char _pad_0[0x90];
    sceVu0FMATRIX *pMat;               // +0x90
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
    void set_posture(float *pos, float (*mat)[4]);
};

class classPHYSICS {
public:
    PHYSICS_DATA *pData;               // +0x0
    unsigned char _pad_4[8];
    PHYSICS_JNT *pJnt;                 // +0xc
    classRIGIDBODY *pRigid;            // +0x10
    void jnt_initialize(unsigned int jnt_no);
};

extern sceVu0FMATRIX rigid_mat;


void classPHYSICS::jnt_initialize(unsigned int jnt_no)
{
    sceVu0FVECTOR rigid_pos;
    unsigned int work;
    PHYSICS_JNT *pJnt;
    unsigned int work_num;
    sceVu0FVECTOR *pVertex;
    sceVu0FVECTOR *pCollision;

    pJnt = &this->pJnt[jnt_no];
    pJnt->m3 = 0;
    pJnt->m1 = 0;
    pJnt->m2 = 0;
    sceVu0CopyMatrix(rigid_mat, pData->pMat[jnt_no]);
    sceVu0ScaleVectorXYZ(rigid_pos, rigid_mat[3], 0.01f);
    sceVu0ScaleVectorXYZ(rigid_mat[3], rigid_mat[3], 0.0f);
    pRigid[jnt_no].set_posture(rigid_pos, rigid_mat);
    sceVu0CopyMatrix(rigid_mat, pRigid[jnt_no].mat);
    sceVu0ScaleVectorXYZ(rigid_mat[3], rigid_mat[3], 100.0f);
    sceVu0CopyVector(pJnt->pos, rigid_mat[3]);
    pVertex = pJnt->pVertex;
    work_num = pJnt->work_num;
    pCollision = pJnt->pCollision;
    for (work = 0; work < work_num; work++) {
        sceVu0ApplyMatrix(pJnt->pVertex[work], rigid_mat, pCollision[work]);
        sceVu0ApplyMatrix(pJnt->pVertex2[work], rigid_mat, pCollision[work]);
    }
    sceVu0CopyVector(pRigid[jnt_no].speed, pJnt->speed);
    sceVu0CopyVector(pRigid[jnt_no].rot_speed, pJnt->rot_speed);
}

#endif
