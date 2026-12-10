// Recovered from c_vram.cpp: get_tex_handle at 0x12f0a0, 296 bytes.
// get_tex_handle

#ifndef RECOVERED_GET_TEX_HANDLE_CPP
#define RECOVERED_GET_TEX_HANDLE_CPP

// classVRAM::get_tex_handle at 0x12f0a0 (296 bytes, c_vram.cpp).

class classTEX_HANDLE;

struct TEX_NODE {
    unsigned int mKind : 24;   // +0x0
    unsigned int mAttr : 8;
    unsigned char _pad_4[0x10 - 4];
    classTEX_HANDLE * mpHandle; // +0x10
    TEX_NODE * pNext;          // +0x14
};

class classVRAM {
public:
    unsigned char mUse;        // +0x0
    unsigned char mFrame;      // +0x1
    unsigned char _pad_2[42];
    TEX_NODE * mpTop;          // +0x2c
    unsigned char _pad_30[112 - 0x30];
    classTEX_HANDLE * get_tex_handle(unsigned char Frame, unsigned int Kind);
};

static inline bool vram_free(classVRAM * p)
{
    return !p->mUse;
}

static inline TEX_NODE * node_search(classVRAM * p, unsigned int Kind)
{
    TEX_NODE * pNode;

    for (pNode = p->mpTop; pNode; pNode = pNode->pNext) {
        if (pNode->mKind == Kind)
            return pNode;
    }
    return 0;
}

classTEX_HANDLE * classVRAM::get_tex_handle(unsigned char Frame, unsigned int Kind)
{
    classVRAM * pV;
    TEX_NODE * pNode;
    int i;

    for (pV = this; !vram_free(pV) && pV->mFrame != Frame; pV++)
        ;
    if (pV) {
        pNode = node_search(pV, Kind);
        if (pNode)
            return pNode->mpHandle;
        return 0;
    }
    pV = this;
    for (i = 0; i < 10; i++, pV++) {
        if (pV->mUse) {
            pNode = node_search(pV, Kind);
            if (pNode)
                return pNode->mpHandle;
        }
    }
    return 0;
}

#endif
