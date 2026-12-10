// Recovered from c_model.cpp: set_group_env_plus_def at 0x150e70, 360 bytes.
// GS packet setup

// classMODEL::set_group_env_plus_def at 0x150e70, 360 bytes.

#ifndef RECOVERED_SET_GROUP_ENV_PLUS_DEF_CPP
#define RECOVERED_SET_GROUP_ENV_PLUS_DEF_CPP

class classTEX_HANDLE {
public:
    unsigned long get_tex0(unsigned int no, unsigned int clut);
};

class classVRAM {
public:
    classTEX_HANDLE *get_tex_handle(unsigned char group, unsigned int id);
};

struct GS_AD {
    unsigned long data;
    unsigned long addr;
};

struct MD_OBJ_GROUP_ENV {
    GS_AD giftag;                   // +0x00
    GS_AD tex0;                     // +0x10
};

struct MD_PARTS_ENV {
    GS_AD giftag;                   // +0x00
    GS_AD alpha;                    // +0x10
    GS_AD test;                     // +0x20
    GS_AD zbuf;                     // +0x30
};

struct MD_OBJ_GROUP_ENV_PLUS {
    GS_AD giftag;                   // +0x00
    GS_AD prmodecont;               // +0x10
    GS_AD frame;                    // +0x20
    GS_AD tex0;                     // +0x30
    GS_AD alpha;                    // +0x40
    GS_AD test;                     // +0x50
    GS_AD zbuf;                     // +0x60
    GS_AD giftag2;                  // +0x70
    GS_AD prmodecont2;              // +0x80
    GS_AD frame2;                   // +0x90
    GS_AD tex0_2;                   // +0xa0
    GS_AD alpha2;                   // +0xb0
    GS_AD test2;                    // +0xc0
    GS_AD zbuf2;                    // +0xd0
};

struct MOD_PARTS_TBL {
    unsigned char _pad_0[0x25];
    unsigned char mClut;            // +0x25
};

class classMODEL {
public:
    void set_group_env_plus_def(MD_OBJ_GROUP_ENV_PLUS *pGenv_p, MD_OBJ_GROUP_ENV *pGenv, MD_PARTS_ENV *pPenv, MOD_PARTS_TBL *pParts_tbl);
};

extern classVRAM DAT_004ecd50;

void classMODEL::set_group_env_plus_def(MD_OBJ_GROUP_ENV_PLUS *pGenv_p, MD_OBJ_GROUP_ENV *pGenv, MD_PARTS_ENV *pPenv, MOD_PARTS_TBL *pParts_tbl)
{
    classTEX_HANDLE *pTex;

    pTex = DAT_004ecd50.get_tex_handle(0, 31);
    pGenv_p->giftag.data = 0x1000000000000006;
    pGenv_p->giftag.addr = 0xe;
    pGenv_p->prmodecont.data = 0x8000000000;
    pGenv_p->prmodecont.addr = 0x3b;
    pGenv_p->frame.data = 0;
    pGenv_p->frame.addr = 8;
    pGenv_p->tex0.data = pGenv->tex0.data;
    pGenv_p->tex0.addr = 6;
    pGenv_p->alpha.data = pPenv->alpha.data;
    pGenv_p->alpha.addr = 0x47;
    pGenv_p->test.data = pPenv->test.data;
    pGenv_p->test.addr = 0x42;
    pGenv_p->zbuf.data = pPenv->zbuf.data;
    pGenv_p->zbuf.addr = 0;
    pGenv_p->giftag2.data = 0x1000000000000006;
    pGenv_p->giftag2.addr = 0xe;
    pGenv_p->prmodecont2.data = 0x8000000080;
    pGenv_p->prmodecont2.addr = 0x3b;
    pGenv_p->frame2.data = 5;
    pGenv_p->frame2.addr = 8;
    pGenv_p->tex0_2.data = pTex->get_tex0(0, pParts_tbl->mClut) & ~0x400000000;
    pGenv_p->tex0_2.addr = 6;
    pGenv_p->alpha2.data = 0x5020a;
    pGenv_p->alpha2.addr = 0x47;
    pGenv_p->test2.data = 0x8000000068;
    pGenv_p->test2.addr = 0x42;
    pGenv_p->zbuf2.data = pPenv->zbuf.data | 0x40;
    pGenv_p->zbuf2.addr = 0;
}

#endif
