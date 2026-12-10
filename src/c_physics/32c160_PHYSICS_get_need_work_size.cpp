// Recovered from c_physics.cpp: PHYSICS_get_need_work_size at 0x32c160, 316 bytes.
// group1 clean C

#ifndef RECOVERED_PHYSICS_GET_NEED_WORK_SIZE_CPP
#define RECOVERED_PHYSICS_GET_NEED_WORK_SIZE_CPP

// Recovered from c_physics.cpp: PHYSICS_get_need_work_size at 0x32c160,
// 316 bytes.
// Work size a model needs for physics: zero unless one of its parts has
// physics (bit 0x80 of part +0x28) or it is model 4/7, which also gets a
// 4 KB block per joint. Otherwise joint records (160 and 272 bytes, each
// table 16-byte aligned) plus three 16-byte vectors per vertex (8 when a
// joint has no vertices), plus a 16-byte header.

struct MODEL_PART {
    char pad[0x28];
    unsigned char m28;
    char tail[0x50 - 0x29];
};

class classMODEL {
public:
    char pad[0x68];
    unsigned short mParts_num;      // +0x68
    unsigned short mJnt_num;        // +0x6a
    char pad6c[0x78 - 0x6c];
    MODEL_PART *mParts;             // +0x78
};

unsigned int PHYSICS_get_total_vertex_num(classMODEL *pModel, unsigned int jnt_no);

#define ALIGN16(x) (((x) + 15) & ~15)

unsigned int PHYSICS_get_need_work_size(classMODEL *pModel, unsigned int group, unsigned int id)
{
    int physics = 0;
    unsigned int i;
    unsigned int size = 0;
    unsigned int vertex_num;
    MODEL_PART *pParts;

    for (i = 0; i < pModel->mParts_num; i++) {
        if (pModel->mParts[i].m28 & 0x80) {
            physics = 1;
            break;
        }
    }
    if (!physics && group == 4 && id == 7) {
        physics = 1;
        size = pModel->mJnt_num << 12;
    }
    if (physics) {
        size += pModel->mJnt_num * 160;
        size = ALIGN16(size);
        size += pModel->mJnt_num * 272;
        size = ALIGN16(size);
        for (unsigned int j = 0; j < pModel->mJnt_num; j++) {
            vertex_num = PHYSICS_get_total_vertex_num(pModel, j);
            if (vertex_num == 0) {
                vertex_num = 8;
            }
            size += vertex_num * 16;
            size += vertex_num * 16;
            size += vertex_num * 16;
        }
        size += 16;
    }
    return size;
}

#endif
