// Recovered from c_shadow.cpp: entry at 0x3bf2d0, 408 bytes.
// inline_miner clean C

#ifndef RECOVERED_ENTRY_CPP
#define RECOVERED_ENTRY_CPP

// classSHADOW::entry at 0x3bf2d0 (c_shadow.cpp), rewritten from the kit.

class classMODEL {
public:
    unsigned int mAttribute;        // +0x0
};

class SHADOW_MODEL_HDR {
public:
    unsigned int type;
    classMODEL *pModel;
    classMODEL *pParent_model;
    unsigned int reserved;
};
class SHADOW_MODEL_PANEL : public SHADOW_MODEL_HDR {
public:
    float light_dir[4];
    float plane[4];
    float thickness;
    unsigned char alpha;
    unsigned char _pad2_11[11];
};
class SHADOW_MODEL_PLANNER : public SHADOW_MODEL_HDR {
public:
    float light_dir[4];
    float plane[4];
    unsigned short attr;
    unsigned char id;
    unsigned char alpha;
    unsigned int uid;
    unsigned char _pad3_8[8];
};
class SHADOW_MODEL_PROJECTION : public SHADOW_MODEL_HDR {
public:
    unsigned char resolution;
    unsigned char jitter;
    unsigned char alpha;
    unsigned char light_type;
    unsigned char _pad4_12[12];
    float light_pos[4];
};
class SHADOW_MODEL_REFLECT : public SHADOW_MODEL_HDR {
public:
    float height;
};

struct SHADOW_MODEL_WORK {
    SHADOW_MODEL_HDR hdr;
    unsigned char _pad_10[0x40 - 0x10];
};

class classSHADOW {
public:
    SHADOW_MODEL_WORK mWork[128];   // +0x0
    int mModel_num;                 // +0x2000
    unsigned char _pad_2004[8];
    unsigned char mEntryPanel;      // +0x200c
    unsigned char mEntryPlanner;    // +0x200d
    unsigned char mEntryProjection; // +0x200e
    unsigned char mEntryReflect;    // +0x200f

    SHADOW_MODEL_HDR *entry(unsigned int type, classMODEL *pModel, classMODEL *pParent_model);
};

SHADOW_MODEL_HDR *classSHADOW::entry(unsigned int type, classMODEL *pModel, classMODEL *pParent_model)
{
    SHADOW_MODEL_WORK *pWork;

    if (!pModel) {
        return 0;
    }
    if (pModel->mAttribute & 0x400009) {
        return 0;
    }
    pWork = &mWork[mModel_num++];
    pWork->hdr.pModel = pModel;
    pWork->hdr.pParent_model = pParent_model;
    pWork->hdr.type = type;
    switch (type) {
    case 0:
        break;
    case 1: {
        SHADOW_MODEL_PANEL *p = (SHADOW_MODEL_PANEL *)pWork;
        p->light_dir[0] = -0.25f;
        p->light_dir[1] = -1.0f;
        p->light_dir[2] = -0.25f;
        p->plane[0] = 0.0f;
        p->plane[1] = 1.0f;
        p->plane[2] = 0.0f;
        p->plane[3] = -2700.0f;
        p->thickness = 1.0f;
        p->alpha = 96;
        mEntryPanel = 1;
        break;
    }
    case 2: {
        SHADOW_MODEL_PLANNER *p = (SHADOW_MODEL_PLANNER *)pWork;
        p->light_dir[0] = -0.25f;
        p->light_dir[1] = -1.0f;
        p->light_dir[2] = -0.25f;
        p->light_dir[3] = 0.0f;
        p->plane[0] = 0.0f;
        p->plane[1] = 1.0f;
        p->plane[2] = 0.0f;
        p->plane[3] = -2.0f;
        p->attr = 1;
        p->id = 0;
        p->alpha = 64;
        mEntryPlanner = 1;
        break;
    }
    case 3: {
        SHADOW_MODEL_PROJECTION *p = (SHADOW_MODEL_PROJECTION *)pWork;
        p->resolution = 1;
        p->jitter = 1;
        p->alpha = 128;
        p->light_type = 1;
        p->light_pos[0] = 1.0f;
        p->light_pos[1] = -1.0f;
        p->light_pos[2] = 1.0f;
        mEntryProjection = 1;
        break;
    }
    case 4: {
        SHADOW_MODEL_PROJECTION *p = (SHADOW_MODEL_PROJECTION *)pWork;
        p->resolution = 1;
        p->jitter = 1;
        p->alpha = 128;
        p->light_type = 1;
        p->light_pos[0] = 1.0f;
        p->light_pos[1] = -1.0f;
        p->light_pos[2] = 1.0f;
        mEntryProjection = 1;
        break;
    }
    case 5:
        break;
    case 6:
        ((SHADOW_MODEL_REFLECT *)pWork)->height = 0.0f;
        mEntryReflect = 1;
        break;
    }
    return &pWork->hdr;
}

#endif
