// Recovered from c_world_route.cpp: route_list_create_world at 0x2983f0, 616 bytes.
// Dijkstra min-select: pNode load before the if (cost <= len), block-scoped selected node

// classWORLD_ROUTE::route_list_create_world at 0x2983f0, 616 bytes.

#ifndef RECOVERED_ROUTE_LIST_CREATE_WORLD_CPP
#define RECOVERED_ROUTE_LIST_CREATE_WORLD_CPP

struct LMAP_ROUTE_AREA_INFO;

struct LMAP_ROUTE_LINK_INFO {
    short mEnable;                          // +0x0
    unsigned short mLen;                    // +0x2
    LMAP_ROUTE_AREA_INFO *pNode;            // +0x4
};

struct LMAP_ROUTE_AREA_INFO {
    unsigned short mNo;                     // +0x0
    unsigned short mId;                     // +0x2
    signed char mLink_num;                  // +0x4
    unsigned char _pad_5;
    signed char m6;                         // +0x6
    unsigned char _pad_7[40 - 7];
    LMAP_ROUTE_LINK_INFO mLink[8];          // +0x28
};

struct WMAP_LOCAL_MAP_INFO {
    unsigned char _pad_0[0x4c];
    int mNode_num;                          // +0x4c
    LMAP_ROUTE_AREA_INFO *mpNode;           // +0x50
};

struct ROUTE_SEARCH_NODE_WORK {
    signed char mFlag;                      // +0x0
    signed char m1;                         // +0x1
    short mParent;                          // +0x2
    unsigned int mCost;                     // +0x4
    LMAP_ROUTE_AREA_INFO *pNode;            // +0x8
    ROUTE_SEARCH_NODE_WORK *pPrev;          // +0xc
    ROUTE_SEARCH_NODE_WORK *pNext;          // +0x10
};

class classWORLD_ROUTE {
public:
    short mRoute_num;                       // +0x0
    short mRoute[4097];                     // +0x2
    ROUTE_SEARCH_NODE_WORK mSearch_node[(0x16004 - 0x2004) / 20]; // +0x2004
    ROUTE_SEARCH_NODE_WORK *mpOpen_top;     // +0x16004
    ROUTE_SEARCH_NODE_WORK *mpOpen_end;     // +0x16008
    void search_node_init_world(void);
    int route_list_create_world(int s_node_id, int g_node_id);
};

struct WORLD_MAP_ROUTE {
    int mNode_num;                          // +0x0
    LMAP_ROUTE_AREA_INFO **mpNode;          // +0x4
};

extern WORLD_MAP_ROUTE DAT_00526f20;

int classWORLD_ROUTE::route_list_create_world(int s_node_id, int g_node_id)
{
    int pool_rest;
    unsigned int len;
    int node_id;
    int i;
    ROUTE_SEARCH_NODE_WORK *pSearch_node;
    ROUTE_SEARCH_NODE_WORK *pSearch_node2;
    LMAP_ROUTE_AREA_INFO *pNode;
    LMAP_ROUTE_LINK_INFO *pLink;

    if (!DAT_00526f20.mNode_num) {
        return 0;
    }
    search_node_init_world();
    pool_rest = DAT_00526f20.mNode_num;
    mSearch_node[s_node_id].mCost = 0;
    node_id = -1;
    while (pool_rest) {
        len = 0x7fffffff;
        node_id = -1;
        for (pSearch_node = mpOpen_top; pSearch_node; pSearch_node = pSearch_node->pNext) {
            pNode = pSearch_node->pNode;
            if (pSearch_node->mCost <= len) {
                node_id = pNode->mId;
                len = pSearch_node->mCost;
            }
        }
        if (node_id == -1) {
            break;
        }
        pool_rest--;
        {
        ROUTE_SEARCH_NODE_WORK *pS = &mSearch_node[node_id];
        pS->mFlag = 1;
        if (pS->pPrev == 0) {
            mpOpen_top = pS->pNext;
        } else {
            pS->pPrev->pNext = pS->pNext;
        }
        if (pS->pNext == 0) {
            mpOpen_end = pS->pPrev;
        } else {
            pS->pNext->pPrev = pS->pPrev;
        }
        {
        LMAP_ROUTE_AREA_INFO *pA = DAT_00526f20.mpNode[node_id];
        pLink = pA->mLink;
        for (i = 0; i < pA->mLink_num; i++, pLink++) {
            pSearch_node2 = &mSearch_node[pLink->pNode->mId];
            if (!pSearch_node2->mFlag && !pSearch_node2->m1) {
                if (pS->mCost + pLink->mLen < pSearch_node2->mCost) {
                    pSearch_node2->mCost = pS->mCost + pLink->mLen;
                    pSearch_node2->mParent = node_id;
                }
            }
        }
        }
        }
        if (node_id == g_node_id) {
            break;
        }
    }
    if (node_id != g_node_id) {
        return 0;
    }
    mRoute_num = 0;
    i = 4096;
    while (i-- && g_node_id >= 0) {
        mRoute[mRoute_num++] = g_node_id;
        g_node_id = mSearch_node[g_node_id].mParent;
    }
    if (mRoute_num < 2) {
        return 0;
    }
    return 1;
}

#endif
