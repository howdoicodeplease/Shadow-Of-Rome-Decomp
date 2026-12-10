// Recovered from c_pl_change.cpp: main at 0x310050, 996 bytes.
// classPL_CHANGE::main; first-try structure

#ifndef RECOVERED_MAIN_CPP
#define RECOVERED_MAIN_CPP

class classADJ_OBJ;
class classADJ_SCR;
class classHEAP;
class classHIT;
class classLOCKON;
class classLOCKON_MAN;
class classMDR_MAN;
class classMESSAGE;
class classMODEL;
class classPAD;
class classRESOURCE;
class classTEX_HANDLE;
class classVRAM;
class classWEAPON;
class classWORK_MAN;
class classCHAIN;
struct CHAIN_HEAD;
struct MOD_HEAD;

struct MDR_MAN_INFO {
    char pad0[0xc];
    CHAIN_HEAD *pChain_head;
};

class classPLAYER {
public:
    unsigned char m0;
    unsigned char m1;
    unsigned char m2;
    unsigned char m3;
    unsigned char m4;
    char pad5[0x14 - 5];
    unsigned char m14;
    unsigned char m15;
    unsigned char m16;
    unsigned char m17;
    char pad18[0x40 - 0x18];
    MOD_HEAD *pMod_head;            // +0x40
    char pad44[0x50 - 0x44];
    char model[0x90 - 0x50];        // +0x50 classMODEL
    float mPos[4];                  // +0x90
    char padA0[0xb2 - 0xa0];
    unsigned short mDir_y;          // +0xb2
    char padB4[0x174 - 0xb4];
    void *m174;
    char pad178[0x22c - 0x178];
    classCHAIN *pChain;             // +0x22c
    char pad230[0x260 - 0x230];
    char m260[0x280 - 0x260];
    char adj_obj[0x3b0 - 0x280];    // +0x280
    char adj_scr[0x430 - 0x3b0];    // +0x3b0
    char hit[0x43c - 0x430];        // +0x430
    char lockon[0x51c - 0x43c];     // +0x43c
    classWEAPON *pWep[13];          // +0x51c
    char pad550[0x6c2 - 0x550];
    unsigned char m6c2;
    char pad6c3[0x7c0 - 0x6c3];
    void *pWork_model;              // +0x7c0
    void *m7c4;                     // +0x7c4
};

class classPL_CHANGE {
public:
    unsigned char mMode;
    char pad1[3];
    unsigned char m4;
    unsigned char m5;
    int main();
    void set_cloth_om(classPLAYER *pPl);
};

extern classPLAYER *DAT_004e6e60;
extern signed char DAT_004e6e70;
extern int DAT_004be30c;
extern int DAT_004be310;
extern unsigned short DAT_004be338;
extern unsigned short DAT_004be33a;
extern unsigned int DAT_004ea16c;
extern char DAT_004bc400[];
extern char DAT_004f0830[];
extern char DAT_004bd6c0[];
extern char DAT_004e7080[];
extern char DAT_004bf9c0[];
extern char DAT_004a1040[];
extern char DAT_004ecd50[];
extern char DAT_004e69e0[];
extern char DAT_004b1bf8[] __attribute__((section(".sdata")));

extern "C" void vib_reset(void *, int);
extern "C" int queue_update(void *, short, unsigned char);
extern "C" int info_delete(void *, unsigned char, unsigned char, unsigned char);
extern "C" void weapon_quit(classWEAPON *);
extern "C" void heap_free(void *, void *);
extern "C" void adj_obj_free(void *);
extern "C" void adj_scr_free(void *);
extern "C" void hit_free(void *);
extern "C" int lockon_remove(void *, void *);
extern "C" void lockon_free(void *);
extern "C" int player_resource_free(void *);
extern "C" void player_data_load(void *, unsigned char, unsigned char);
extern "C" MDR_MAN_INFO *info_get(void *, classPLAYER *);
extern "C" void func_126f60(const char *);
extern "C" classTEX_HANDLE *get_tex_handle(void *, unsigned char, unsigned int);
extern "C" unsigned int Model_need_work_size(MOD_HEAD *, unsigned int);
extern "C" void *heap_malloc(void *, unsigned int, int);
extern "C" void work_man_free(void *, classPLAYER *);
extern "C" void model_init(void *, MOD_HEAD *, classTEX_HANDLE *, unsigned char *, unsigned int);
extern "C" void init_parts_disp_control(void *, unsigned char, unsigned char, unsigned char);
extern "C" MDR_MAN_INFO *mdr_search(void *, unsigned char, unsigned char, short);
extern "C" unsigned int chain_get_work_size(CHAIN_HEAD *);
extern "C" void chain_init(classCHAIN *, CHAIN_HEAD *);

int classPL_CHANGE::main()
{
    int d0;
    classPLAYER *pPl;
    classTEX_HANDLE *pTex_handle;
    MDR_MAN_INFO *pInfo;
    unsigned int wksize;
    float x, y, z;
    unsigned short dir;

    pPl = DAT_004e6e60;
    if (DAT_004e6e70 != 1) return -1;
    if (pPl->m2 == DAT_004be30c) return -1;
    switch (mMode) {
    case 0:
        mMode++;
        vib_reset(DAT_004bc400, pPl->m6c2);
        queue_update(DAT_004f0830, -1, 255);
        DAT_004ea16c |= 0x4000;
        m4 = pPl->m2;
        m5 = pPl->m4;
        info_delete(DAT_004b1bf8, pPl->m1, pPl->m2, pPl->m3);
        break;
    case 1:
        mMode++;
        x = pPl->mPos[0];
        dir = pPl->mDir_y;
        y = pPl->mPos[1];
        z = pPl->mPos[2];
        for (d0 = 0; d0 < 13; d0++) {
            if (pPl->pWep[d0]) weapon_quit(pPl->pWep[d0]);
        }
        if (pPl->pChain) {
            heap_free(DAT_004bd6c0, pPl->pChain);
            pPl->pChain = 0;
        }
        if (pPl->pWork_model) heap_free(DAT_004bd6c0, pPl->pWork_model);
        if (pPl->m7c4) heap_free(DAT_004bd6c0, pPl->m7c4);
        adj_obj_free(pPl->adj_obj);
        adj_scr_free(pPl->adj_scr);
        hit_free(pPl->hit);
        lockon_remove(DAT_004e7080, pPl->lockon);
        lockon_free(pPl->lockon);
        player_resource_free(DAT_004bf9c0);
        DAT_004be338 = DAT_004be30c;
        DAT_004be33a = DAT_004be310;
        player_data_load(DAT_004bf9c0, DAT_004be338, 0);
        pPl->m2 = DAT_004be338;
        pPl->m4 = DAT_004be33a;
        pInfo = info_get(DAT_004b1bf8, pPl);
        if (pInfo == 0) {
            func_126f60(DAT_004a1040);
            while (1) {
            }
        }
        pTex_handle = get_tex_handle(DAT_004ecd50, 2, (pPl->m3 << 16) + (pPl->m2 << 8));
        wksize = Model_need_work_size(pPl->pMod_head, 0);
        pPl->pWork_model = heap_malloc(DAT_004bd6c0, wksize, 16);
        if (pPl->pWork_model == 0) {
            work_man_free(DAT_004e69e0, pPl);
            return -1;
        }
        model_init(pPl->model, pPl->pMod_head, pTex_handle, (unsigned char *)pPl->pWork_model, 0x4000);
        pPl->m174 = pPl->m260;
        init_parts_disp_control(pPl->model, pPl->m1, pPl->m2, pPl->m4);
        pInfo = mdr_search(DAT_004b1bf8, pPl->m1, pPl->m2, pPl->m3);
        if (pInfo && pInfo->pChain_head) {
            pPl->pChain = (classCHAIN *)heap_malloc(DAT_004bd6c0, chain_get_work_size(pInfo->pChain_head), 16);
            if (pPl->pChain) chain_init(pPl->pChain, pInfo->pChain_head);
        }
        pPl->mPos[0] = x;
        pPl->mPos[1] = y;
        pPl->mPos[2] = z;
        pPl->mDir_y = dir;
        pPl->m14 = 0;
        pPl->m15 = 0;
        pPl->m16 = 0;
        pPl->m17 = 0;
    case 2:
        DAT_004ea16c &= ~0x4000;
        set_cloth_om(pPl);
        return -1;
    }
    return 0;
}

#endif
