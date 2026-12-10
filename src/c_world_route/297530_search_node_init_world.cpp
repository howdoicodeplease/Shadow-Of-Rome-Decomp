// Recovered from c_world_route.cpp: search_node_init_world at 0x297530, 256 bytes.
// search_node_init_world matched (group2)

#ifndef RECOVERED_SEARCH_NODE_INIT_WORLD_CPP
#define RECOVERED_SEARCH_NODE_INIT_WORLD_CPP

// classWORLD_ROUTE::search_node_init_world at 0x297530 (c_world_route.cpp).

struct LMAP_ROUTE_AREA_INFO {
    unsigned char _pad_0[4];
    signed char m4;                // +0x4
    unsigned char _pad_5;
    signed char m6;                // +0x6
};

struct ROUTE_SEARCH_NODE_WORK {
    unsigned char mFlag;           // +0x0
    signed char m1;                // +0x1
    short mParent;                 // +0x2
    int mCost;                     // +0x4
    LMAP_ROUTE_AREA_INFO * pNode;  // +0x8
    ROUTE_SEARCH_NODE_WORK * pPrev; // +0xc
    ROUTE_SEARCH_NODE_WORK * pNext; // +0x10
};

class classWORLD_ROUTE {
public:
    unsigned char _pad_0[0x2004];
    ROUTE_SEARCH_NODE_WORK mSearch_node[(0x16004 - 0x2004) / 20]; // +0x2004
    ROUTE_SEARCH_NODE_WORK * mpOpen_top; // +0x16004
    ROUTE_SEARCH_NODE_WORK * mpOpen_end; // +0x16008
    void search_node_init_world(void);
};

extern int DAT_00526f20;
extern LMAP_ROUTE_AREA_INFO ** DAT_00526f24;

void classWORLD_ROUTE::search_node_init_world(void)
{
    int cnt;
    ROUTE_SEARCH_NODE_WORK * pSearch_node;
    LMAP_ROUTE_AREA_INFO ** ppNode;
    LMAP_ROUTE_AREA_INFO * pNode;

    pSearch_node = mSearch_node;
    cnt = DAT_00526f20;
    ppNode = DAT_00526f24;
    mpOpen_top = 0;
    mpOpen_end = 0;
    while (cnt--) {
        pSearch_node->mFlag = 0;
        pSearch_node->m1 = (*ppNode)->m6;
        pSearch_node->mParent = -1;
        pSearch_node->mCost = 0x7fffffff;
        pSearch_node->pPrev = 0;
        pSearch_node->pNext = 0;
        pSearch_node->pNode = *ppNode;
        pNode = *ppNode;
        if (pNode->m4 && !pNode->m6) {
            if (!mpOpen_top) {
                mpOpen_top = pSearch_node;
            } else {
                mpOpen_end->pNext = pSearch_node;
            }
            pSearch_node->pPrev = mpOpen_end;
            mpOpen_end = pSearch_node;
        }
        pSearch_node++;
        ppNode++;
    }
}

#endif
