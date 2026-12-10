// Recovered from c_enemy_plot.cpp: round_course_entry at 0x317700, 696 bytes.
// classENEMY_PLOT::round_course_entry; indicate_area_entry template, node_work_get_id inline

#ifndef RECOVERED_ROUND_COURSE_ENTRY_CPP
#define RECOVERED_ROUND_COURSE_ENTRY_CPP

#include "include/vu0.h"

struct EMR_FILE_HEAD {
    unsigned char _pad_0[4];
    int course_num;        // +0x4
    unsigned char _pad_8[8];
};

struct EMR_FILE_COURSE_HEAD {
    unsigned short id;     // +0x0
    short node_num;        // +0x2
    unsigned char _pad_4[12];
};

struct EMR_FILE_NODE_DATA {
    unsigned char id;          // +0x00
    unsigned char _pad_1[3];
    float wait;                // +0x04
    signed char link_num;      // +0x08
    unsigned char _pad_9[3];
    unsigned char link_id[4];  // +0x0c
    float pos[3];              // +0x10
    unsigned char _pad_1c[4];
};

struct EMPLOT_EMR_NODE_WORK {
    unsigned short id;                 // +0x00
    short no;                          // +0x02
    int link_num;                      // +0x04
    unsigned char link_id[4];          // +0x08
    float wait;                        // +0x0c
    EMPLOT_EMR_NODE_WORK *pLink[4];    // +0x10
    sceVu0FVECTOR pos;                 // +0x20
};

struct EMPLOT_EMR_COURSE_WORK {
    unsigned short id;                 // +0x0
    short node_num;                    // +0x2
    EMPLOT_EMR_NODE_WORK *pNode;       // +0x4
};

class classHEAP {
public:
    unsigned int * malloc(unsigned int size, int align);
};

extern classHEAP Heap;

extern "C" void * memset(void * dst, int value, unsigned int size);

class classENEMY_PLOT {
public:
    int mEmr_course_num;                              // +0x00
    EMPLOT_EMR_COURSE_WORK *mpEmr_course_adr;         // +0x04
    int round_course_entry(signed char * pFile_adr);
    EMPLOT_EMR_NODE_WORK *node_work_get_id(EMPLOT_EMR_COURSE_WORK *work, int id);
};

inline EMPLOT_EMR_NODE_WORK *classENEMY_PLOT::node_work_get_id(EMPLOT_EMR_COURSE_WORK *work, int id)
{
    int i;
    EMPLOT_EMR_NODE_WORK *p = work->pNode;

    if (p == 0) {
        return 0;
    }
    for (i = 0; i < work->node_num; i++) {
        if (p->id == id) {
            return p;
        }
        p++;
    }
    return 0;
}

int classENEMY_PLOT::round_course_entry(signed char * pFile_adr)
{
    EMR_FILE_HEAD *pFile_head;
    EMR_FILE_COURSE_HEAD *pFile_course_head;
    EMPLOT_EMR_COURSE_WORK *pCourse_work;
    EMR_FILE_NODE_DATA *pFile_node;
    EMPLOT_EMR_NODE_WORK *pNode;
    int *pOffset;
    int c;
    int n;
    int i;
    int size;

    pFile_head = (EMR_FILE_HEAD *)pFile_adr;
    mEmr_course_num = pFile_head->course_num;
    size = mEmr_course_num * sizeof(EMPLOT_EMR_COURSE_WORK);
    mpEmr_course_adr = (EMPLOT_EMR_COURSE_WORK *)Heap.malloc(size, 16);
    if (!mpEmr_course_adr) {
        return 0;
    }
    memset(mpEmr_course_adr, 0, size);
    pOffset = (int *)(pFile_adr + sizeof(EMR_FILE_HEAD));
    pCourse_work = mpEmr_course_adr;
    for (c = 0; c < mEmr_course_num; c++, pOffset++, pCourse_work++) {
        pFile_course_head = (EMR_FILE_COURSE_HEAD *)(pFile_adr + *pOffset);
        pCourse_work->id = pFile_course_head->id;
        pCourse_work->node_num = pFile_course_head->node_num;
        size = pCourse_work->node_num * sizeof(EMPLOT_EMR_NODE_WORK);
        pCourse_work->pNode = (EMPLOT_EMR_NODE_WORK *)Heap.malloc(size, 16);
        if (!pCourse_work->pNode) {
            pCourse_work->node_num = 0;
            continue;
        }
        memset(pCourse_work->pNode, 0, size);
        pFile_node = (EMR_FILE_NODE_DATA *)(pFile_course_head + 1);
        pNode = pCourse_work->pNode;
        for (n = 0; n < pCourse_work->node_num; n++, pFile_node++, pNode++) {
            pNode->id = pFile_node->id;
            pNode->no = n;
            pNode->link_num = pFile_node->link_num;
            pNode->link_id[0] = pFile_node->link_id[0];
            pNode->link_id[1] = pFile_node->link_id[1];
            pNode->link_id[2] = pFile_node->link_id[2];
            pNode->link_id[3] = pFile_node->link_id[3];
            pNode->pos[0] = pFile_node->pos[0];
            pNode->pos[1] = pFile_node->pos[1];
            pNode->pos[2] = pFile_node->pos[2];
            pNode->pos[3] = 1.0f;
            pNode->wait = pFile_node->wait;
        }
    }
    pCourse_work = mpEmr_course_adr;
    for (c = 0; c < mEmr_course_num; c++, pCourse_work++) {
        pNode = pCourse_work->pNode;
        for (n = 0; n < pCourse_work->node_num; n++, pNode++) {
            for (i = 0; i < pNode->link_num; i++) {
                EMPLOT_EMR_NODE_WORK *p = node_work_get_id(pCourse_work, pNode->link_id[i]);
                if (p) {
                    pNode->pLink[i] = p;
                }
            }
        }
    }
    return 1;
}

#endif
