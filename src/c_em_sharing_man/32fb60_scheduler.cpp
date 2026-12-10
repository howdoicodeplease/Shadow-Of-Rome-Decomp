// Recovered from c_em_sharing_man.cpp: scheduler at 0x32fb60, 608 bytes.
// route turn and sight check scheduler

#ifndef RECOVERED_SCHEDULER_CPP
#define RECOVERED_SCHEDULER_CPP

// Recovered from c_em_sharing_man.cpp: classEM_SHARING_MAN::scheduler at 0x32fb60, 608 bytes.
// classEM_SHARING_MAN::scheduler: runs one frame of the shared enemy work.
// Each list entry's route request is handled: the entry whose turn it is
// does a full route search, the others a quick route list search. Then the
// entry's sight check counters advance and a pending sight check is run.
// The turn moves to the next entry (wrapping to the list top) when used.

#ifndef RECOVERED_EM_SHARING_MAN_SCHEDULER_CPP
#define RECOVERED_EM_SHARING_MAN_SCHEDULER_CPP

#include "include/vu0.h"

class classOBJ_MODEL;

class classLOCKON_MAN {
public:
    int target_check_sight(classOBJ_MODEL *, float *, classOBJ_MODEL *, float, short, short, int, int, int);
};

class classEM_SHARING {
public:
    signed char req;                   // +0x0
    signed char req_old;               // +0x1
    signed char result;                // +0x2
    signed char m3;                    // +0x3
    unsigned char turn_flag;           // +0x4
    unsigned char _pad_5[0x20 - 5];
    sceVu0FVECTOR m20;                 // +0x20
    sceVu0FVECTOR m30;                 // +0x30
    unsigned char _pad_40[0x4b - 0x40];
    signed char m4b;                   // +0x4b
    unsigned char _pad_4c[0x70 - 0x4c];
    signed char sight_req;             // +0x70
    signed char sight_cnt;             // +0x71
    signed char sight_bit;             // +0x72
    signed char sight_timer;           // +0x73
    classOBJ_MODEL *pSight_tgt;        // +0x74
    signed char sight_result;          // +0x78
    unsigned char _pad_79[3];
    short sight_ang_y;                 // +0x7c
    short sight_ang_x;                 // +0x7e
    sceVu0FVECTOR sight_pos;           // +0x80
    float sight_dist;                  // +0x90
    short sight_m94;                   // +0x94
    unsigned char _pad_96[0x9c - 0x96];
    classOBJ_MODEL *pSight_own;        // +0x9c

    void sight_search_check_bit_set(void);
};

struct EM_SHARING_LIST {
    classEM_SHARING *pClass;           // +0x0
    EM_SHARING_LIST *pPrev;            // +0x4
    EM_SHARING_LIST *pNext;            // +0x8
};

class classEM_SHARING_MAN {
public:
    EM_SHARING_LIST *pList_top;        // +0x0
    unsigned char _pad_4[8];
    EM_SHARING_LIST *pList_turn;       // +0xc

    void scheduler(void);
    int route_search_now_turn(classEM_SHARING *);
    int route_list_search(classEM_SHARING *, int);
};

extern unsigned int DAT_004ea170;
extern classLOCKON_MAN DAT_004e7080;

void classEM_SHARING_MAN::scheduler(void)
{
    classEM_SHARING *pClass;
    EM_SHARING_LIST *pList;
    int route_list_task_cnt;
    int route_list_chg_req;

    if (DAT_004ea170 & 0x40000000) return;
    route_list_task_cnt = 1;
    for (pList = pList_top; pList != 0; pList = pList->pNext) {
        pClass = pList->pClass;
        route_list_chg_req = 0;
        if (pClass != 0) {
            pClass->req_old = pClass->req;
            if (route_list_task_cnt != 0 && pList == pList_turn) {
                pClass->turn_flag = 1;
                if (pClass->req == 1) {
                    route_search_now_turn(pClass);
                    route_list_task_cnt--;
                    pClass->result = 1;
                }
                route_list_chg_req = 1;
            } else {
                pClass->turn_flag = 0;
                switch (pClass->req) {
                case 2:
                case 1:
                    if (route_list_search(pClass, 1) == -1) {
                        sceVu0CopyVector(pClass->m30, pClass->m20);
                        pClass->m3 = pClass->m4b;
                    }
                    pClass->result = 2;
                    break;
                case 3:
                    break;
                default:
                    pClass->result = 0;
                    break;
                }
            }
            pClass->req = 0;
            pClass->sight_cnt = (pClass->sight_cnt + 1) % 6;
            pClass->sight_bit = (pClass->sight_bit << 1) & 0x3f;
            if (pClass->sight_req != 0 && pClass->pSight_own != 0 && pClass->pSight_tgt != 0) {
                if (DAT_004e7080.target_check_sight(pClass->pSight_own, pClass->sight_pos, pClass->pSight_tgt,
                                                    pClass->sight_dist, pClass->sight_ang_x, pClass->sight_ang_y,
                                                    1, pClass->sight_cnt, pClass->sight_m94)) {
                    pClass->sight_search_check_bit_set();
                }
                pClass->sight_result = 1;
                if (--pClass->sight_timer <= 0) {
                    pClass->sight_result = 2;
                }
            } else {
                pClass->sight_result = 0;
                pClass->pSight_tgt = 0;
            }
            pClass->sight_req = 0;
        } else {
            pClass->result = -1;
        }
        if (route_list_chg_req != 0 && pList_turn != 0) {
            pList_turn = pList_turn->pNext;
            if (pList_turn == 0) {
                pList_turn = pList_top;
            }
        }
    }
}

#endif

#endif
