// Recovered from c_physics.cpp: init at 0x32ce30, 1696 bytes.
// clean C

#ifndef RECOVERED_INIT_CPP
#define RECOVERED_INIT_CPP

// Recovered from c_physics.cpp: classPHYSICS::init at 0x32ce30, 1696 bytes.
// Lays the joint table, the rigid bodies and the collision points out in the
// caller's buffer. Each joint gets its position from the model, the welded
// vertices of its part as collision points and a box rigid body sized from
// their bounds. Returns the first free byte of the buffer.

#ifndef RECOVERED_PHYSICS_INIT_CPP
#define RECOVERED_PHYSICS_INIT_CPP

#include "include/vu0.h"


struct MOD_VERTEX {
    float x;
    float y;
    float z;
};

struct MOD_OBJ_GROUP_TBL {
    unsigned short vertex_num;      // +0x0
    unsigned short pad2;
    MOD_VERTEX *pVertex;            // +0x4
    unsigned char pad8[8];
    unsigned char *pJnt_no;         // +0x10
};

struct MODEL_PART {
    unsigned char pad0[0x28];
    unsigned char flag;             // +0x28
    unsigned char pad29[0x50 - 0x29];
};

struct MODEL_GROUP {
    unsigned char pad0[0x14];
    MOD_OBJ_GROUP_TBL **ppGroup_tbl; // +0x14
    unsigned char pad18[0x180 - 0x18];
};

struct MODEL_JNT {
    unsigned char pad0[0xd5];
    unsigned char parent;           // +0xd5
    unsigned char padd6[0xe0 - 0xd6];
};

class classMODEL {
public:
    unsigned char _pad_0[104];
    unsigned short mParts_num;      // +0x68
    unsigned short mJnt_num;        // +0x6a
    unsigned char _pad_6c[8];
    sceVu0FVECTOR *mpOfs;           // +0x74
    MODEL_PART *mpParts;            // +0x78
    MODEL_GROUP *mpGroups;          // +0x7c
    MODEL_JNT *mpJnt;               // +0x80
};

struct PHYSICS_JNT {
    unsigned char m0;                  // +0x0
    unsigned char m1;                  // +0x1
    unsigned char m2;                  // +0x2
    unsigned char m3;                  // +0x3
    unsigned char m4;                  // +0x4
    unsigned char _pad_5[3];
    unsigned int m8;                   // +0x8
    sceVu0FVECTOR *pCollision;         // +0xc
    sceVu0FVECTOR pos;                 // +0x10
    unsigned char _pad_20[0x10];
    sceVu0FVECTOR size;                // +0x30
    sceVu0FVECTOR speed;               // +0x40
    sceVu0FVECTOR rot_speed;           // +0x50
    sceVu0FVECTOR pos2;                // +0x60
    sceVu0FVECTOR *pVertex;            // +0x70
    sceVu0FVECTOR *pVertex2;           // +0x74
    unsigned int work_num;             // +0x78
    unsigned char _pad_7c[0xa0 - 0x7c];
};

class classRIGIDBODY {
public:
    unsigned char _pad_0[0x110];
    void init(void);
};

class classPHYSICS {
public:
    classMODEL *mpModel;            // +0x0
    unsigned int mGroup;            // +0x4
    unsigned int mId;               // +0x8
    PHYSICS_JNT *mpJnt;             // +0xc
    classRIGIDBODY *mpRigid;        // +0x10
    unsigned char *init(unsigned char *pBuf, classMODEL *pModel, unsigned int group, unsigned int id);
};

extern sceVu0FVECTOR min_pos;
extern sceVu0FVECTOR max_pos;
extern sceVu0FVECTOR DAT_0046eab0[8];

void RIGIDBODY_box_init(classRIGIDBODY *pRigid, float sg, float x, float y, float z);
unsigned int PHYSICS_get_total_vertex_num(classMODEL *pModel, unsigned int jnt_no);
float Vu0_distance(float *, float *);

unsigned char *classPHYSICS::init(unsigned char *pBuf, classMODEL *pModel, unsigned int group, unsigned int id)
{
    unsigned int jnt;
    PHYSICS_JNT *pJnt;
    sceVu0FVECTOR *pOfs;
    unsigned int total_vertex_num;
    unsigned int parts_no;
    MOD_OBJ_GROUP_TBL *pGroup_tbl;
    MOD_VERTEX *pVertex;
    sceVu0FVECTOR *pCollision;
    unsigned int vertex_num;
    unsigned int v;
    unsigned int vn;
    float distance;

    mpModel = pModel;
    mGroup = group;
    mId = id;
    pBuf = (unsigned char *)(((unsigned int)pBuf + 15) & ~15);
    mpJnt = (PHYSICS_JNT *)pBuf;
    pBuf += pModel->mJnt_num * sizeof(PHYSICS_JNT);
    pBuf = (unsigned char *)(((unsigned int)pBuf + 15) & ~15);
    mpRigid = (classRIGIDBODY *)pBuf;
    pBuf += pModel->mJnt_num * sizeof(classRIGIDBODY);
    pBuf = (unsigned char *)(((unsigned int)pBuf + 15) & ~15);

    for (jnt = 0; jnt < pModel->mJnt_num; jnt++) {
        PHYSICS_JNT *pJnt = &mpJnt[jnt];
        pJnt->m4 = 1;
        pJnt->pCollision = DAT_0046eab0;
        pJnt->work_num = 8;
        pJnt->size[0] = 60.0f;
        pJnt->size[1] = 30.0f;
        pJnt->size[2] = 40.0f;
        RIGIDBODY_box_init(&mpRigid[jnt], pJnt->size[0] * pJnt->size[1] * pJnt->size[2], 0.015f * pJnt->size[0], 0.015f * pJnt->size[1], 0.015f * pJnt->size[2]);
        pJnt->m0 = 0;
        pJnt->m1 = 0;
        pJnt->m3 = 0;
        pJnt->speed[0] = 0.0f;
        pJnt->speed[1] = 0.0f;
        pJnt->speed[2] = 0.0f;
        pJnt->speed[3] = 0.0f;
        pJnt->rot_speed[0] = 0.0f;
        pJnt->rot_speed[1] = 0.0f;
        pJnt->rot_speed[2] = 0.0f;
        pJnt->rot_speed[3] = 0.0f;
        pJnt->m8 = 263;
    }

    for (jnt = 0; jnt < pModel->mJnt_num; jnt++) {
        pJnt = &mpJnt[jnt];
        mpRigid[jnt].init();
        MODEL_JNT *pMj = &mpModel->mpJnt[jnt];
        pOfs = &mpModel->mpOfs[jnt];
        if (pMj->parent == 0xff) {
            pJnt->pos[0] = (*pOfs)[0];
            pJnt->pos[1] = (*pOfs)[1];
            pJnt->pos[2] = (*pOfs)[2];
            pJnt->pos[3] = 1.0f;
        } else {
            sceVu0AddVector(pJnt->pos, mpJnt[pMj->parent].pos, *pOfs);
            pJnt->pos[3] = 1.0f;
        }
        total_vertex_num = PHYSICS_get_total_vertex_num(mpModel, jnt);
        if (total_vertex_num != 0) {
            pJnt->pCollision = (sceVu0FVECTOR *)pBuf;
            pJnt->work_num = total_vertex_num;
            pBuf += pJnt->work_num * 16;
            for (parts_no = 0; parts_no < pModel->mParts_num; parts_no++) {
                MODEL_GROUP *pGroup = &pModel->mpGroups[parts_no];
                if (pModel->mpParts[parts_no].flag & 0x80) {
                    pGroup_tbl = *pGroup->ppGroup_tbl;
                    pVertex = pGroup_tbl->pVertex;
                    if ((*pGroup_tbl->pJnt_no >> 2) == jnt) {
                        min_pos[0] = 65536.0f;
                        min_pos[1] = 65536.0f;
                        min_pos[2] = 65536.0f;
                        max_pos[0] = -65536.0f;
                        max_pos[1] = -65536.0f;
                        max_pos[2] = -65536.0f;
                        vertex_num = 0;
                        pCollision = pJnt->pCollision;
                        for (v = 0; v < pGroup_tbl->vertex_num; v++) {
                            pCollision[vertex_num][0] = pVertex->x;
                            pCollision[vertex_num][1] = pVertex->y;
                            pCollision[vertex_num][2] = pVertex->z;
                            sceVu0SubVector(pCollision[vertex_num], pCollision[vertex_num], pJnt->pos);
                            pCollision[vertex_num][3] = 1.0f;
                            for (vn = 0; vn < vertex_num; vn++) {
                                distance = Vu0_distance(pCollision[vertex_num], pCollision[vn]);
                                if (distance < 8.0f) {
                                    break;
                                }
                            }
                            if (vn < vertex_num) {
                                sceVu0AddVector(pCollision[vn], pCollision[vn], pCollision[vertex_num]);
                                sceVu0ScaleVector(pCollision[vn], pCollision[vn], 0.5f);
                            } else {
                                if (!(min_pos[0] <= pCollision[vertex_num][0])) {
                                    min_pos[0] = pCollision[vertex_num][0];
                                }
                                if (!(min_pos[1] <= pCollision[vertex_num][1])) {
                                    min_pos[1] = pCollision[vertex_num][1];
                                }
                                if (!(min_pos[2] <= pCollision[vertex_num][2])) {
                                    min_pos[2] = pCollision[vertex_num][2];
                                }
                                if (max_pos[0] < pCollision[vertex_num][0]) {
                                    max_pos[0] = pCollision[vertex_num][0];
                                }
                                if (max_pos[1] < pCollision[vertex_num][1]) {
                                    max_pos[1] = pCollision[vertex_num][1];
                                }
                                if (max_pos[2] < pCollision[vertex_num][2]) {
                                    max_pos[2] = pCollision[vertex_num][2];
                                }
                                vertex_num++;
                            }
                            pVertex++;
                        }
                        sceVu0SubVector(pJnt->size, max_pos, min_pos);
                        if (pJnt->size[0] < 2.0f) {
                            pJnt->size[0] = 2.0f;
                        }
                        if (pJnt->size[1] < 2.0f) {
                            pJnt->size[1] = 2.0f;
                        }
                        if (pJnt->size[2] < 2.0f) {
                            pJnt->size[2] = 2.0f;
                        }
                        sceVu0ScaleVector(pJnt->size, pJnt->size, 1.0f);
                        RIGIDBODY_box_init(&mpRigid[jnt], pJnt->size[0] * pJnt->size[1] * pJnt->size[2], 0.015f * pJnt->size[0], 0.015f * pJnt->size[1], 0.015f * pJnt->size[2]);
                        break;
                    }
                }
            }
        }
    }

    for (jnt = 0; jnt < pModel->mJnt_num; jnt++) {
        PHYSICS_JNT *pJnt = &mpJnt[jnt];
        pJnt->m4 = 0;
        pJnt->pVertex = (sceVu0FVECTOR *)pBuf;
        pBuf += pJnt->work_num * 16;
        pJnt->pVertex2 = (sceVu0FVECTOR *)pBuf;
        pBuf += pJnt->work_num * 16;
    }
    return pBuf;
}

#endif

#endif
