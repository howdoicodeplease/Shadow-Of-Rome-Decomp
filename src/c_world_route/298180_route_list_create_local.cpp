// Recovered from c_world_route.cpp: route_list_create_local at 0x298180, 624 bytes.
// min-select: loop-local pNode loaded before the if

#ifndef RECOVERED_ROUTE_LIST_CREATE_LOCAL_CPP
#define RECOVERED_ROUTE_LIST_CREATE_LOCAL_CPP

struct LMAP_ROUTE_AREA_INFO;

struct LMAP_ROUTE_LINK_INFO {
    short mEnable;                          // +0x0
    unsigned short mLen;                    // +0x2
    LMAP_ROUTE_AREA_INFO *pNode;            // +0x4
};

struct LMAP_ROUTE_AREA_INFO {
    unsigned short mNo;                     // +0x0
    unsigned char _pad_2[2];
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
    void search_node_init_local(WMAP_LOCAL_MAP_INFO *pLmap_info);
    int route_list_create_local(WMAP_LOCAL_MAP_INFO *pLmap_info, int s_node_id, int g_node_id);
};

int classWORLD_ROUTE::route_list_create_local(WMAP_LOCAL_MAP_INFO *pLmap_info, int s_node_id, int g_node_id)
{
    int pool_rest;
    unsigned int len;
    int node_id;
    int i;
    ROUTE_SEARCH_NODE_WORK *pSearch_node;
    ROUTE_SEARCH_NODE_WORK *pSearch_node2;
    LMAP_ROUTE_AREA_INFO *pCk_node;
    LMAP_ROUTE_LINK_INFO *pLink;
    unsigned int cost;
    int cnt;

    if (!pLmap_info->mNode_num) {
        return 0;
    }
    search_node_init_local(pLmap_info);
    pool_rest = pLmap_info->mNode_num;
    mSearch_node[s_node_id].mCost = 0;
    node_id = -1;
    while (pool_rest) {
        len = 0x7fffffff;
        node_id = -1;
        for (pSearch_node = mpOpen_top; pSearch_node; pSearch_node = pSearch_node->pNext) {
            LMAP_ROUTE_AREA_INFO *pN = pSearch_node->pNode;
            if (pSearch_node->mCost <= len) {
                node_id = pN->mNo;
                len = pSearch_node->mCost;
                pCk_node = pN;
            }
        }
        if (node_id == -1) {
            break;
        }
        pool_rest--;
        pSearch_node = &mSearch_node[node_id];
        pSearch_node->mFlag = 1;
        if (pSearch_node->pPrev == 0) {
            mpOpen_top = pSearch_node->pNext;
        } else {
            pSearch_node->pPrev->pNext = pSearch_node->pNext;
        }
        if (pSearch_node->pNext == 0) {
            mpOpen_end = pSearch_node->pPrev;
        } else {
            pSearch_node->pNext->pPrev = pSearch_node->pPrev;
        }
        i = pCk_node->mLink_num;
        pLink = pCk_node->mLink;
        while (i--) {
            if (pLink->mEnable) {
                pSearch_node2 = &mSearch_node[pLink->pNode->mNo];
                if (!pSearch_node2->mFlag && !pSearch_node2->m1) {
                    cost = pSearch_node->mCost + pLink->mLen;
                    if (cost < pSearch_node2->mCost) {
                        pSearch_node2->mCost = cost;
                        pSearch_node2->mParent = node_id;
                    }
                }
            }
            pLink++;
        }
        if (node_id == g_node_id) {
            break;
        }
    }
    if (node_id != g_node_id) {
        return 0;
    }
    mRoute_num = 0;
    cnt = 4096;
    while (cnt-- && g_node_id >= 0) {
        mRoute[mRoute_num++] = g_node_id;
        g_node_id = mSearch_node[g_node_id].mParent;
    }
    if (mRoute_num < 2) {
        return 0;
    }
    return 2;
}

#endif
