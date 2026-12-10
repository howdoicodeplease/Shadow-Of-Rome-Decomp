// Recovered from c_actor.cpp: actor_init at 0x2ac740, 2000 bytes.
// classACTOR::actor_init; volatile-source light copy x4, short last params, pAdr reused in <64 branch

// classACTOR::actor_init at 0x2ac740.
#ifndef RECOVERED_ACTOR_INIT_CPP
#define RECOVERED_ACTOR_INIT_CPP

typedef unsigned long u_long;

class MOD_HEAD;
class classTEX_HANDLE;
class classMDR_MAN;
class classVRAM;
class classHEAP;
class classWORK_MAN;
class classCHAIN;
class classMIMESEQ;
class classCOLOR;
class classRESOURCE;

void *operator new(unsigned int, void *);

class classMODEL_VBASE {
public:
    unsigned int mFlag __attribute__((aligned(16)));
    unsigned char _pad_4[0x40 - 4];
    float mPos[4];                  // +0x40
    unsigned char _pad_50[0x60 - 0x50];
    short mDir[4];                  // +0x60
    unsigned char _pad_68[0x124 - 0x68];
    float (*mpScale)[4];            // +0x124
    unsigned char _pad_128[0x1b0 - 0x128];
    virtual void vf0(void);
};

class classMODEL_V : public classMODEL_VBASE {
public:
    virtual void vf0(void);
};

struct ACT_INIT {
    unsigned char vram;
    unsigned char group;
    unsigned char id;
    unsigned char pad;
};

struct ETC_INIT {
    short area;
    ACT_INIT *pTbl;
};

struct CHR_PARAM {
    short m0;
    short m2;
    int pad4;
    u_long m8;
};

struct CHR_LIGHT {
    signed char b[4];
    int w;
    int pad[2];
    float v[4];
};

struct CHR_INITPARAM {
    unsigned char _pad_0[0x14];
    CHR_LIGHT *pLight;              // +0x14
};

struct MDR_INFO {
    unsigned char _pad_0[0xc];
    void *pChain;                   // +0xc
    void *pMime;                    // +0x10
};

struct FACIAL_INFO {
    int m0;
    void *pData;
};

class classACTOR {
public:
    unsigned char mBe_flag;         // +0x0
    unsigned char m1;
    unsigned char mAct_no;          // +0x2
    unsigned char m3;
    unsigned char mKind;            // +0x4
    unsigned char mAttr;            // +0x5
    unsigned short mWork_status;    // +0x6
    unsigned char mGroup;           // +0x8
    unsigned char mId;              // +0x9
    unsigned char mType;            // +0xa
    unsigned char _pad_b[9];
    unsigned char mRno0;            // +0x14
    unsigned char mRno1;            // +0x15
    unsigned char _pad_16[0x40 - 0x16];
    MOD_HEAD *mpLoad_model;         // +0x40
    unsigned char _pad_44[0x50 - 0x44];
    classMODEL_V mModel;            // +0x50
    unsigned char _pad_210[0x22c - 0x210];
    classCHAIN *mpChain;            // +0x22c
    classMIMESEQ *mpMime;           // +0x230
    unsigned char _pad_234[0x260 - 0x234];
    float mScale[4];                // +0x260
    unsigned char _pad_270[0x300 - 0x270];
    float m300;                     // +0x300
    short m304;                     // +0x304
    unsigned char _pad_306[0x448 - 0x306];
    u_long m448;                    // +0x448
    unsigned char _pad_450[0x698 - 0x450];
    unsigned char *mpModel_buf;     // +0x698
    unsigned char _pad_69c[4];
    short mFrame;                   // +0x6a0
    unsigned char _pad_6a2[2];
    signed char m6a4;               // +0x6a4
    unsigned char _pad_6a5[3];
    unsigned char m6a8;             // +0x6a8
    unsigned char _pad_6a9[7];
    void *m6b0;                     // +0x6b0
    unsigned char _pad_6b4[0x6e0 - 0x6b4];
    CHR_LIGHT mLight[4];            // +0x6e0
    void actor_init(void);
    void actor_move(void);
};

extern ETC_INIT etc_init_tbl[];
extern ACT_INIT act_init_tbl[];
extern unsigned short DAT_004be2e8;
extern unsigned char DAT_004be338;
extern unsigned char DAT_004be33c;
extern classMDR_MAN DAT_004b1bf8 __attribute__((section(".sdata")));
extern classVRAM DAT_004ecd50;
extern classHEAP DAT_004bd6c0;
extern classWORK_MAN DAT_004e69e0;
extern CHR_PARAM *DAT_0043b970[];
extern CHR_INITPARAM *DAT_0043a820[];
extern CHR_PARAM *DAT_00441a10[];
extern CHR_INITPARAM *DAT_004418f0[];
extern classRESOURCE DAT_004bf9c0;
extern unsigned char DAT_0053e30a;
extern unsigned short DAT_0053e320;
extern classCOLOR DAT_00551110;

extern "C" int info_get_d(classMDR_MAN *, classACTOR *, unsigned char, unsigned char, unsigned char);
extern "C" classTEX_HANDLE *get_tex_handle(classVRAM *, unsigned char, unsigned int);
extern "C" int Model_need_work_size(MOD_HEAD *, unsigned int);
extern "C" unsigned char *malloc(classHEAP *, unsigned int, int);
extern "C" void free(classWORK_MAN *, classACTOR *);
extern "C" unsigned char *init(classMODEL_V *, MOD_HEAD *, classTEX_HANDLE *, unsigned char *, unsigned int);
extern "C" void init_parts_disp_control(classMODEL_V *, unsigned char, unsigned char, unsigned char);
extern "C" int get_parts_no(classMODEL_V *, unsigned int);
extern "C" void parts_disp_off(classMODEL_V *, int);
extern "C" void parts_disp_change(classMODEL_V *, int, int);
extern "C" MDR_INFO *search(classMDR_MAN *, unsigned char, unsigned char, short);
extern "C" int get_work_size(void *);
extern "C" void FUN_003280f0(classCHAIN *, void *);
extern "C" void set_state(classCHAIN *, int, int);
extern "C" FACIAL_INFO *Get_facial_info(classRESOURCE *, unsigned char, unsigned char, short);
extern "C" void FUN_0031c4a0(classMIMESEQ *, void *, classMODEL_V *);
extern "C" void seek_frame(classMIMESEQ *, int);
extern "C" void color_set_act(classCOLOR *, classACTOR *, int);

static inline void CopyVec(float *d, volatile float *s)
{
    float x = s[0];
    float y = s[1];
    float z = s[2];
    float w = s[3];

    d[0] = x;
    d[1] = y;
    d[2] = z;
    d[3] = w;
}

static inline void CopyLight(CHR_LIGHT *d, CHR_LIGHT *s)
{
    d->b[0] = s->b[0];
    d->b[1] = s->b[1];
    d->b[2] = s->b[2];
    d->b[3] = s->b[3];
    d->w = s->w;
    CopyVec(d->v, s->v);
}

void classACTOR::actor_init(void)
{
    unsigned char vram;
    unsigned char group;
    unsigned char id;
    unsigned char type = 0;
    classTEX_HANDLE *pTex_handle;
    ACT_INIT *pAdr = 0;
    int file_size;
    ETC_INIT *tbl;
    CHR_PARAM *pParam_tbl;
    CHR_INITPARAM *pInitparam_tbl;
    MDR_INFO *pInfo;
    int wksize;
    FACIAL_INFO *pFacial;
    int frame;

    mRno0++;
    mRno1 = 0;
    mBe_flag = 7;
    m6a8 = 0;
    if (mAct_no == 0) {
        group = mGroup;
        id = mId;
        vram = 3;
        if (group == 0) {
            vram = 2;
        }
    } else if (mAct_no < 64) {
        pAdr = &act_init_tbl[mAct_no];
        vram = pAdr->vram;
        group = pAdr->group;
        id = pAdr->id;
    } else {
        for (tbl = etc_init_tbl; tbl->area >= 0; tbl++) {
            if (DAT_004be2e8 == tbl->area) {
                pAdr = tbl->pTbl;
                pAdr += mAct_no - 64;
                break;
            }
        }
        vram = pAdr->vram;
        group = pAdr->group;
        id = pAdr->id;
    }
    if (vram == 2 && group == 0) {
        id = DAT_004be338;
        type = DAT_004be33c;
    }
    info_get_d(&DAT_004b1bf8, this, group, id, type);
    if (group == 2 && id == 45) {
        pTex_handle = get_tex_handle(&DAT_004ecd50, vram, (type << 16) + 0x2c02);
    } else if (group == 4 && id == 13) {
        pTex_handle = get_tex_handle(&DAT_004ecd50, vram, (type << 16) + 0x0c04);
    } else if (group == 2 && id == 50) {
        pTex_handle = get_tex_handle(&DAT_004ecd50, vram, (type << 16) + 0x3102);
    } else if (group == 4 && id == 190) {
        pTex_handle = get_tex_handle(&DAT_004ecd50, vram, (type << 16) + 0xbc04);
    } else if (group == 4 && id == 202) {
        pTex_handle = get_tex_handle(&DAT_004ecd50, vram, (type << 16) + 0x2202);
    } else {
        pTex_handle = get_tex_handle(&DAT_004ecd50, vram, group + ((type << 16) + (id << 8)));
    }
    file_size = Model_need_work_size(mpLoad_model, 0);
    mpModel_buf = malloc(&DAT_004bd6c0, file_size, 16);
    if (mpModel_buf == 0) {
        free(&DAT_004e69e0, this);
        return;
    }
    new ((void *)&mModel) classMODEL_V;
    init(&mModel, mpLoad_model, pTex_handle, mpModel_buf, 0x1c00);
    mModel.mpScale = (float (*)[4])mScale;
    init_parts_disp_control(&mModel, group, id, mKind);
    if (group <= 2u || group == 8) {
        if (group == 0 && id == 16 && type == 1) {
            parts_disp_off(&mModel, get_parts_no(&mModel, 0xfc00a950));
        }
        if (group == 2 && id == 241) {
            parts_disp_off(&mModel, get_parts_no(&mModel, 0xfc00a950));
        }
    }
    if (group == 2 && (id == 4 || id == 9 || id == 10)) {
        if (m6a4) {
            parts_disp_change(&mModel, 1, 9);
        } else {
            parts_disp_change(&mModel, 0, 9);
        }
    }
    mModel.mPos[0] = mModel.mPos[1] = mModel.mPos[2] = 0.0f;
    mModel.mDir[0] = 0;
    mModel.mDir[1] = 0;
    mModel.mDir[2] = 0;
    mFrame = 256;
    m6b0 = 0;
    pParam_tbl = 0;
    pInitparam_tbl = 0;
    switch (group) {
    case 2:
        pParam_tbl = DAT_0043b970[id];
        pInitparam_tbl = DAT_0043a820[id];
        break;
    case 1:
        pParam_tbl = DAT_00441a10[id];
        pInitparam_tbl = DAT_004418f0[id];
        break;
    case 0:
        pParam_tbl = DAT_0043b970[1];
        pInitparam_tbl = DAT_0043a820[1];
        break;
    }
    if (pParam_tbl) {
        m304 = pParam_tbl->m0;
        m300 = pParam_tbl->m2;
        m448 = pParam_tbl->m8;
    }
    if (pInitparam_tbl && pInitparam_tbl->pLight) {
        CHR_LIGHT *pL = pInitparam_tbl->pLight;
        CopyLight(&mLight[0], pL++);
        CopyLight(&mLight[1], pL++);
        CopyLight(&mLight[2], pL++);
        CopyLight(&mLight[3], pL);
    }
    pInfo = search(&DAT_004b1bf8, mGroup, mId, mType);
    if (pInfo && pInfo->pChain) {
        wksize = get_work_size(pInfo->pChain);
        mpChain = (classCHAIN *)malloc(&DAT_004bd6c0, wksize, 16);
        if (mpChain) {
            FUN_003280f0(mpChain, pInfo->pChain);
            set_state(mpChain, 1, 180);
        }
    }
    if (pInfo) {
        pFacial = Get_facial_info(&DAT_004bf9c0, mGroup, mId, DAT_0053e30a);
        frame = DAT_0053e320;
        if (pFacial) {
            pInfo->pMime = pFacial->pData;
            mpMime = (classMIMESEQ *)malloc(&DAT_004bd6c0, 128, 16);
            if (mpMime) {
                FUN_0031c4a0(mpMime, pInfo->pMime, &mModel);
                if (frame > 0) {
                    seek_frame(mpMime, frame);
                }
            }
        }
    }
    if (group == 8) {
        if (id >= 128) {
            mModel.mFlag |= 4;
        }
        if ((mAttr & 0xc0) == 0x40) {
            color_set_act(&DAT_00551110, this, 1);
        } else {
            color_set_act(&DAT_00551110, this, 0);
        }
    }
    actor_move();
}

#endif
