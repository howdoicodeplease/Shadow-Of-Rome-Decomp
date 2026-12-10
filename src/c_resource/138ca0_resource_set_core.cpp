// Recovered from c_resource.cpp: resource_set_core at 0x138ca0, 7976 bytes.
// resource_set_core: return pBuf as goto end, per-call-site locals fix regalloc

#ifndef RECOVERED_RESOURCE_SET_CORE_CPP
#define RECOVERED_RESOURCE_SET_CORE_CPP

// classRESOURCE::resource_set_core at 0x138ca0 (c_resource.cpp)

class classAREA;
class classTEX_HANDLE;
class classVRAM;
class classMESSAGE;
class classHEAP;
class classSYSTEM;
class MOD_HEAD;
class CHAIN_HEAD;
class FCE_HEADER;
class LIGHT_HDR;

void * operator new(unsigned int, void *);

class FILE_LINK_INFO {
public:
    unsigned char Link_type;
    unsigned char Group;
    unsigned char Id;
    unsigned char Type;
    unsigned int Ofs;
    unsigned int Size;
    unsigned int Custom32;
};

class LIGHT_LIST {
public:
    unsigned int num;
    LIGHT_HDR *(pLight[32]);
};

class MDR_MAN_INFO {
public:
    MDR_MAN_INFO *pNext;
    void *pData;
    unsigned char Group;
    unsigned char Id;
    unsigned char Type;
    unsigned char Entry_type;
    CHAIN_HEAD *pChain;
    FCE_HEADER *pFce;
    unsigned int reserved;
    unsigned char Tex_group;
    unsigned char Tex_id;
    unsigned char Tex_type;
    unsigned char _reserved;
    unsigned int Set_flag;
};

class RESOURCE_INFO {
public:
    unsigned char mFile_id;
    unsigned char mGroup;
    unsigned char mId;
    unsigned char mType;
    unsigned char *mpRes;
    unsigned int mSize;
};

class RES_MAN_INFO {
public:
    unsigned char File_id;
    unsigned char Group;
    unsigned char Id;
    unsigned char Type;
};

class RES_MAN_DAT {
public:
    RES_MAN_INFO Info[256];
};

class classRESOURCE {
public:
    classTEX_HANDLE *(mpBg_tex_handle[2]);
    void (*mpArea_prog)(classAREA *, int);
    short mPl_resource;
    unsigned short mPl_resource_cnt;
    unsigned char *mpPl_resource_data;
    FILE_LINK_INFO *mpPl_resource_info;
    short mPl_resource_ex;
    unsigned short mPl_resource_cnt_ex;
    unsigned char *mpPl_resource_data_ex;
    FILE_LINK_INFO *mpPl_resource_info_ex;
    unsigned char *(mpEvscr_data[8]);
    int mEvscr_data_cnt;
    unsigned int *(mpCamera_data[32]);
    int mCamera_data_cnt;
    unsigned int *(mpEvcam_data[40]);
    int mEvcam_data_cnt;
    unsigned int *(mpStream_data[4]);
    int mStream_data_cnt;
    RESOURCE_INFO mFacial_data[16];
    int mFacial_data_cnt;
    RESOURCE_INFO mEffect_data[16];
    int mEffect_data_cnt;
    unsigned char *(mpEfc_ovl_data[2]);
    unsigned char mpEfc_ovl_type[2];
    unsigned char _pad1_2[2];
    int mEfc_ovl_data_cnt;
    unsigned int *mpPl_modle_data;
    RES_MAN_DAT res_man_tbl[14];
    unsigned int res_man_num[14];

    unsigned char * resource_set_core(unsigned char * pBuf, FILE_LINK_INFO * pFile_info);
};

class classMODEL_BASE {
public:
    unsigned char _d0[304] __attribute__((aligned(16)));
    void *mpTex_buf;                        // +0x130
    unsigned char _d1[432 - 308];
    virtual void vf0(void);
};

class classMODEL_SCR : public classMODEL_BASE {
public:
    unsigned char _d2[32];
    virtual void vf0(void);
};

class classSCR {
public:
    classMODEL_SCR *mpModel;
    unsigned char _pad2_12[12];
    classMODEL_SCR mModel;
    unsigned long long mScr_ot[2][257][2];
    unsigned int mPoint_light_num;
    unsigned int Ot_lv;
    unsigned char _pad8_8[8];
};

class classGAME_TASK {
public:
    unsigned char mRno[8];
    unsigned char mExit_flag;
    unsigned char mScr_num;
    unsigned char _pad1_6[6];
    classSCR mSw[2];
};

class SND_SLOT {
public:
    unsigned char _pad0[29];
    unsigned char Id;
    unsigned char Type;
    unsigned char _pad1[72 - 31];
};

class classSNDSYS {
public:
    SND_SLOT Slot[48];
    unsigned char _pad0[12805 - 48 * 72];
    unsigned char mPlayer_Id;
    unsigned char _pad1[2];
    unsigned char mSnd_init_flag;
    unsigned char _pad2;
    unsigned short mPal50_load;
};

struct AREA_PROG_TBL {
    short no;
    void (*func)(classAREA *, int);
};

#define REG_RCNT0_COUNT (*(volatile int *)0x10000000)

extern AREA_PROG_TBL area_prog_tbl[];
extern unsigned short DAT_004be2e8;
extern unsigned short DAT_004be338;
extern unsigned char DAT_00551402;
extern unsigned char DAT_00551404;
extern unsigned int DAT_004ea168;
extern void * DAT_005510f4;
extern unsigned char * DAT_0055583c;
extern unsigned char * DAT_00555964;
extern unsigned char * DAT_005585cc;
extern unsigned char DAT_005585dc;
extern unsigned char * DAT_005585d4[];
extern unsigned char * DAT_005557f4;
extern unsigned char * DAT_00568814;
extern unsigned char * DAT_0056a2e4;
extern unsigned char * DAT_00504804;
extern void * DAT_00555814;
extern void * DAT_005557e0;
extern void * DAT_00555810;
extern void * DAT_00555988;
extern void * DAT_0055598c;
extern void * DAT_00555628;
extern void * DAT_00568d78;
extern void * DAT_0056a2e8;
extern void * DAT_0056931c;
extern void * DAT_004f0830;
extern char DAT_00498c60[];
extern char DAT_00498c90[];

extern classGAME_TASK Game;
extern classSNDSYS Snd;
extern char Vram[];
extern char Message[];
extern char Heap[];
extern char System[];
extern char Adj_scr_man[];
extern char Adj_scr_man2[];
extern char Act_atr[];
extern char World_map[];
extern char Sub_task[];
extern char Noise_spot_man[];
extern char Snd_obst_man[];
extern char Screfc[];
extern char Light[];
extern char Om_color[];
extern char Efc_color[];
extern char Water_ctrl[];
extern char Race_route[];
extern char Item[];
extern char Enemy_plot[];
extern char Weapon_man[];
extern char Cockpit_data[];
extern char Cockpit[];
extern char Em_ctrlcode_man[];
extern char Mess_seq[];
extern char Saveload[];
extern char Palselect_task[];
extern char Title_task[];
extern char Anm_obj[];
extern char Biography[];
extern char Anm_obj2[];
extern char EffAnim[];
extern char Shop[];
extern char Briefing_memo[];
extern char Briefing_task[];
extern char Story_task[];
extern char Result_task[];
extern char Complete_demo[];
extern char Ik_area[] __attribute__((section(".sdata")));
extern char Pos_info_man[] __attribute__((section(".sdata")));
extern char Mimeseq_man[] __attribute__((section(".sdata")));
extern char Mdr_man[] __attribute__((section(".sdata")));
extern unsigned char * DAT_004b1f54 __attribute__((section(".sdata")));

extern "C" void FUN_00125ba0(void *, void *, unsigned int);
extern "C" void FUN_00126f60(char *, ...);
extern "C" void * malloc_heap(void *, unsigned int, int);
extern "C" classTEX_HANDLE * get_tex_handle(void *, unsigned char, unsigned int);
extern "C" classTEX_HANDLE * alloc(void *, void *, unsigned char, unsigned int, unsigned int);
extern "C" int res_man_entry(classRESOURCE *, unsigned char, unsigned char, unsigned char, unsigned char, unsigned char);
extern "C" unsigned char * resource_set_main(classRESOURCE *, FILE_LINK_INFO *, unsigned char *, unsigned char);
extern "C" classTEX_HANDLE * set_vram(classRESOURCE *, unsigned char *, unsigned char, unsigned int);
extern "C" int data_set_heap2(void *, void *, unsigned int);
extern "C" int FUN_00140500(void *, void *, unsigned int);
extern "C" void * new_model_entry(void *, unsigned char *);
extern "C" MDR_MAN_INFO * search(void *, unsigned char, unsigned char, short);
extern "C" unsigned int data_set(void *, unsigned char *, unsigned int);
extern "C" void * system_work_malloc(void *, unsigned int, int);
extern "C" void anime_chariot_moji_data_set(void *, unsigned char *, unsigned int);
extern "C" void anime_salvo_data_set(void *, unsigned char *, unsigned int);
extern "C" void anime_boss_data_set(void *, unsigned char *, unsigned int);
extern "C" void anime_chariot_data_set(void *, unsigned char *, unsigned int);
extern "C" void anime_item_data_set(void *, unsigned char *, unsigned int);
extern "C" void anime_moji_data_set(void *, unsigned char *, unsigned int);
extern "C" void anime_data_set(void *, unsigned char *, unsigned int);
extern "C" int obstruct_entry(void *, unsigned char *);
extern "C" void * set_data(void *, void *, unsigned int, unsigned char);
extern "C" unsigned char * init(classMODEL_SCR *, MOD_HEAD *, classTEX_HANDLE *, unsigned char *, unsigned int);
extern "C" void FUN_00226700(void *, unsigned char *);
extern "C" void set_volume_curv(void *, unsigned char *);
extern "C" int data_divide_move(void *);
extern "C" void route_se_set(void *, void *);
extern "C" int data_divide_set(void *, FILE_LINK_INFO *, unsigned char *, unsigned char);
extern "C" void * code_entry(void *, unsigned char *, int, int, int, int);
extern "C" void * local_map_entry(void *, unsigned char *);
extern "C" int map_entry(void *, unsigned char *);
extern "C" void * FUN_002a7600(void *, unsigned char *, int, int, int);
extern "C" void * entry(void *, unsigned char *);
extern "C" void FUN_002e5940(void *, unsigned char *);
extern "C" void data_load(void *);
extern "C" int FUN_002ef6c0(void *, unsigned char *, unsigned int, unsigned char);
extern "C" int wep_break_area_entry(void *, unsigned char *);
extern "C" int seq_entry(void *, unsigned int *, unsigned int);
extern "C" void FUN_0030b900(void *, void *);
extern "C" int FUN_00311a80(void *, void *);
extern "C" int indicate_area_entry(void *, unsigned char *);
extern "C" int round_course_entry(void *, unsigned char *);
extern "C" int entry_clo(void *, void *, unsigned char, unsigned char, unsigned char);
extern "C" int data_set_heap(void *, void *, unsigned int);
extern "C" int tex_data_set(void *, classTEX_HANDLE *);
extern "C" int anm_data_set(void *, void *);
extern "C" int FUN_00336ae0(void *, void *);
extern "C" void icon_adr_set(void *, unsigned char *, int);
extern "C" int FUN_00348df0(void *, void *);
extern "C" int FUN_00350d90(void *, void *, unsigned int);
extern "C" unsigned char FUN_00361850(void *, void *);
extern "C" void ik_area_set(void *, unsigned char *);
extern "C" int FUN_003ddb90(void *, void *);
extern "C" unsigned int load(void *, void *, unsigned int, unsigned char, unsigned char, unsigned char);
extern "C" int FUN_003f73f0(void *, unsigned char *);

static inline int subscreen_data_load(unsigned char * pAdr, unsigned char id, unsigned char type)
{
    int ret = 1;
    if (pAdr != 0) {
        switch (id) {
        case 11:
        case 12:
        case 13:
        case 16:
        case 17:
            DAT_004ea168 |= 0x8000;
            alloc(Vram, pAdr, 9, (type << 16) + (id << 8) + 35, 1);
            break;
        case 3:
        case 2:
        case 0:
        case 6:
            DAT_004ea168 |= 0x10000;
            alloc(Vram, pAdr, 8, (type << 16) + (id << 8) + 35, 1);
            break;
        }
    } else {
        ret = 0;
    }
    return ret;
}

#define SND_LOAD()                                                          \
    {                                                                       \
        int tick_cnt;                                                       \
        int tick1;                                                          \
        int tick0;                                                          \
        int ret;                                                            \
        data_divide_set(&Snd, pFile_info, pBuf, 0);                         \
        for (ret = data_divide_move(&Snd); ret; ret = data_divide_move(&Snd)) { \
            if (ret > 0) {                                                  \
                tick_cnt = 12;                                              \
                tick0 = REG_RCNT0_COUNT;                                    \
                while (tick_cnt) {                                          \
                    tick1 = REG_RCNT0_COUNT;                                \
                    if (tick0 != tick1) {                                   \
                        tick0 = tick1;                                      \
                        tick_cnt--;                                         \
                    }                                                       \
                }                                                           \
            }                                                               \
        }                                                                   \
    }

unsigned char * classRESOURCE::resource_set_core(unsigned char * pBuf, FILE_LINK_INFO * pFile_info)
{
    int i;
    classSCR * pSw;
    LIGHT_LIST * light_list;
    int cnt;
    RESOURCE_INFO * pInfo;
    MDR_MAN_INFO * pMdr_info;
    unsigned char * pRes_buf;
    unsigned char * pSym_buf;
    classTEX_HANDLE * pSym_tex_handle;

    switch (pFile_info->Link_type) {
    case 3:
        FUN_00125ba0((void *)0x6b0000, pBuf, pFile_info->Size);
        mpArea_prog = 0;
        for (i = 0; area_prog_tbl[i].no >= 0; i++) {
            if (DAT_004be2e8 == area_prog_tbl[i].no) {
                mpArea_prog = area_prog_tbl[i].func;
                break;
            }
        }
        break;
    case 143:
        if (pFile_info->Type == 0 || pFile_info->Type == DAT_00551404) {
            switch (pFile_info->Id) {
            default:
                pBuf = (unsigned char *)set_data(Message, pBuf, pFile_info->Size, pFile_info->Id);
                break;
            case 6:
            case 7:
                pBuf = (unsigned char *)set_data(Message, pBuf, pFile_info->Size, pFile_info->Id);
                break;
            }
        }
        break;
    case 21:
    case 23:
        mpBg_tex_handle[0] = set_vram(this, pBuf, 3, 32);
        break;
    case 22:
        if (res_man_entry(this, 9, pFile_info->Link_type, 32, 1, 0) > 0) {
            DAT_004ea168 |= 0x80000;
            mpBg_tex_handle[1] = alloc(Vram, pBuf, 5, 288, 1);
            pBuf += pFile_info->Size;
        }
        break;
    case 24:
        pSw = &Game.mSw[Game.mScr_num];
        pSw->mpModel = new (&pSw->mModel) classMODEL_SCR;
        pBuf = init(pSw->mpModel, (MOD_HEAD *)pBuf, mpBg_tex_handle[Game.mScr_num], pBuf + pFile_info->Size, 0);
        pSw->Ot_lv = Game.mScr_num + 2;
        Game.mScr_num++;
        break;
    case 25:
        mpCamera_data[mCamera_data_cnt++] = (unsigned int *)pBuf;
        pBuf += pFile_info->Size;
        break;
    case 27:
        new_model_entry(Adj_scr_man, pBuf);
        break;
    case 29:
        FUN_00125ba0(pBuf + pFile_info->Size, pBuf, pFile_info->Size);
        data_set(Act_atr, pBuf, pFile_info->Size);
        pBuf += pFile_info->Size;
        pBuf += pFile_info->Size;
        break;
    case 30:
        new_model_entry(Adj_scr_man2, pBuf);
        break;
    case 31:
        map_entry(World_map, pBuf);
        break;
    case 152:
        if (pFile_info->Group == 35 && pFile_info->Id == 2) {
            if (pFile_info->Type != DAT_00551404)
                break;
            if (res_man_entry(this, 12, pFile_info->Link_type, pFile_info->Group, pFile_info->Id, 0) > 0) {
                alloc(Vram, pBuf, 8, (pFile_info->Id << 8) + pFile_info->Group, 1);
                if (DAT_005510f4 == 0) {
                    DAT_005510f4 = system_work_malloc(System, pFile_info->Size, 128);
                    if (DAT_005510f4)
                        FUN_00125ba0(DAT_005510f4, pBuf, pFile_info->Size);
                    data_load(Sub_task);
                    pBuf += pFile_info->Size;
                }
            }
        } else if (res_man_entry(this, 12, pFile_info->Link_type, pFile_info->Group, pFile_info->Id, pFile_info->Type) > 0) {
            alloc(Vram, pBuf, 8, pFile_info->Group + ((pFile_info->Type << 16) + (pFile_info->Id << 8)), 1);
            pBuf += pFile_info->Size;
        }
        break;
    case 44:
        DAT_004b1f54 = pBuf;
        pBuf += pFile_info->Size;
        break;
    case 45:
        obstruct_entry(Noise_spot_man, pBuf);
        break;
    case 52:
        obstruct_entry(Snd_obst_man, pBuf);
        break;
    case 145:
        switch (pFile_info->Id) {
        case 0:
            if (DAT_0055583c == 0) {
                DAT_0055583c = pBuf;
                pBuf += pFile_info->Size;
            }
            break;
        case 3:
            if (DAT_00555964 == 0) {
                DAT_00555964 = pBuf;
                pBuf += pFile_info->Size;
            }
            break;
        case 11:
            pRes_buf = DAT_005585cc;
            FUN_00125ba0(pRes_buf, pBuf, pFile_info->Size);
            { unsigned char n = DAT_005585dc++; DAT_005585d4[n] = pRes_buf; }
            DAT_005585cc = pRes_buf + ((pFile_info->Size + 15) & ~15);
            break;
        case 12:
            FUN_00125ba0((void *)0xb30000, pBuf, pFile_info->Size);
            DAT_004ea168 |= 0x8000;
            alloc(Vram, (void *)0xb30000, 9, 3107, 1);
            DAT_005557f4 = (unsigned char *)(pFile_info->Size + 0xb30000);
            break;
        case 13:
            pRes_buf = DAT_00568814;
            FUN_00125ba0(pRes_buf, pBuf, pFile_info->Size);
            if (pRes_buf) {
                DAT_004ea168 |= 0x8000;
                alloc(Vram, pRes_buf, 9, 3363, 1);
            }
            DAT_00568814 = pRes_buf + pFile_info->Size;
            break;
        case 16:
        case 17:
            pRes_buf = DAT_0056a2e4;
            FUN_00125ba0(pRes_buf, pBuf, pFile_info->Size);
            subscreen_data_load(pRes_buf, pFile_info->Id, pFile_info->Type);
            DAT_0056a2e4 = pRes_buf + pFile_info->Size;
            break;
        }
        break;
    case 34:
        mpEfc_ovl_type[mEfc_ovl_data_cnt] = 0;
        mpEfc_ovl_data[mEfc_ovl_data_cnt++] = pBuf;
        pBuf += pFile_info->Size;
        break;
    case 35:
        FUN_002e5940(Screfc, pBuf);
        break;
    case 40:
        FUN_00226700(Light, pBuf);
        pBuf += pFile_info->Size;
        break;
    case 55:
        FUN_00226700(Light, pBuf);
        light_list = DAT_00504804 ? (LIGHT_LIST *)(DAT_00504804 + 20) : 0;
        for (cnt = 0; cnt < light_list->num; cnt++) {
            ((unsigned char *)light_list->pLight[cnt])[1] |= 1;
        }
        pBuf += pFile_info->Size;
        break;
    case 36:
        FUN_002ef6c0(Om_color, pBuf, 0, 255);
        pBuf += pFile_info->Size;
        break;
    case 155:
        FUN_002ef6c0(Om_color, pBuf, pFile_info->Id, pFile_info->Type);
        pBuf += pFile_info->Size;
        break;
    case 56:
        FUN_003f73f0(Efc_color, pBuf);
        break;
    case 37:
        Game.mSw[0].mpModel->mpTex_buf = malloc_heap(Heap, pFile_info->Size, 16);
        if (Game.mSw[0].mpModel->mpTex_buf)
            FUN_00125ba0(Game.mSw[0].mpModel->mpTex_buf, pBuf, pFile_info->Size);
        if (Game.mScr_num > 1)
            Game.mSw[1].mpModel->mpTex_buf = Game.mSw[0].mpModel->mpTex_buf;
        break;
    case 38:
        FUN_00361850(Water_ctrl, pBuf);
        break;
    case 39:
        ik_area_set(Ik_area, pBuf);
        break;
    case 41:
        set_volume_curv(&Snd, pBuf);
        break;
    case 42:
        entry(Race_route, pBuf);
        break;
    case 46:
        FUN_00125ba0(Item, pBuf, pFile_info->Size);
        break;
    case 47:
        round_course_entry(Enemy_plot, pBuf);
        break;
    case 48:
        indicate_area_entry(Enemy_plot, pBuf);
        break;
    case 49:
        local_map_entry(World_map, pBuf);
        break;
    case 51:
        mpEfc_ovl_type[mEfc_ovl_data_cnt] = 1;
        mpEfc_ovl_data[mEfc_ovl_data_cnt++] = pBuf;
        pBuf += pFile_info->Size;
        break;
    case 53:
        wep_break_area_entry(Weapon_man, pBuf);
        break;
    case 54:
        route_se_set(&Snd, pBuf);
        break;
    case 128:
        if (pFile_info->Group == 18 || (pFile_info->Group == 16 && pFile_info->Id == 25)
            || (pFile_info->Group == 35 && pFile_info->Id == 18)) {
            if (pFile_info->Type != DAT_00551404)
                break;
            pFile_info->Type = 0;
        }
        set_vram(this, pBuf, 3, pFile_info->Group + ((pFile_info->Type << 16) + (pFile_info->Id << 8)));
        break;
    case 147:
        if (pFile_info->Group == 18) {
            if (pFile_info->Type != DAT_00551404)
                break;
            pFile_info->Type = 0;
        }
        set_vram(this, pBuf, 1, pFile_info->Group + ((pFile_info->Type << 16) + (pFile_info->Id << 8)));
        break;
    case 129:
        switch (pFile_info->Group) {
        case 19:
            if (pFile_info->Id == 1) {
                if (pFile_info->Type != DAT_00551404)
                    break;
                set_vram(this, pBuf, 0, (pFile_info->Id << 8) + pFile_info->Group);
            } else {
                set_vram(this, pBuf, 0, pFile_info->Group + ((pFile_info->Type << 16) + (pFile_info->Id << 8)));
            }
            break;
        default:
            set_vram(this, pBuf, 0, pFile_info->Group + ((pFile_info->Type << 16) + (pFile_info->Id << 8)));
            break;
        }
        break;
    case 144:
        if (pFile_info->Group == 19 && pFile_info->Id == 2) {
            if (pFile_info->Type != DAT_00551404 && pFile_info->Type)
                break;
            set_vram(this, pBuf, 2, (pFile_info->Id << 8) + pFile_info->Group);
        } else {
            set_vram(this, pBuf, 2, pFile_info->Group + ((pFile_info->Type << 16) + (pFile_info->Id << 8)));
        }
        break;
    case 130:
        mEffect_data[mEffect_data_cnt].mpRes = pBuf;
        mEffect_data[mEffect_data_cnt].mId = pFile_info->Id;
        mEffect_data[mEffect_data_cnt].mType = pFile_info->Type;
        mEffect_data[mEffect_data_cnt].mSize = pFile_info->Size;
        mEffect_data_cnt++;
        pBuf += pFile_info->Size;
        break;
    case 43:
        FUN_00125ba0(Cockpit_data, pBuf, 544);
        break;
    case 131:
        if (Snd.mSnd_init_flag == 1)
            break;
        {
        int n;
        for (n = 0; n < 48; n++) {
            if (pFile_info->Id == Snd.Slot[n].Id && pFile_info->Type == Snd.Slot[n].Type)
                goto end;
        }
        }
        if (pFile_info->Id == 5) {
            if (pFile_info->Type == (Snd.mPlayer_Id & 0xf0))
                break;
            Snd.mPlayer_Id = pFile_info->Type;
        }
        if (DAT_00551402 == 2) {
            switch (pFile_info->Id) {
            case 6:
                switch (pFile_info->Type) {
                case 16:
                    Snd.mPal50_load |= 1;
                    goto end;
                case 192:
                    Snd.mPal50_load |= 2;
                    goto end;
                case 216:
                    Snd.mPal50_load |= 4;
                    goto end;
                }
                break;
            case 11:
                switch (pFile_info->Type) {
                case 83:
                    Snd.mPal50_load |= 8;
                    goto end;
                case 85:
                    Snd.mPal50_load |= 0x10;
                    goto end;
                case 86:
                    Snd.mPal50_load |= 0x20;
                    goto end;
                case 176:
                    Snd.mPal50_load |= 0x40;
                    goto end;
                }
                break;
            case 12:
                if (pFile_info->Type == 82) {
                    Snd.mPal50_load |= 0x80;
                    goto end;
                }
                break;
            }
        }
        SND_LOAD()
        break;
    case 192:
        pBuf = resource_set_main(this, pFile_info, pBuf, 2);
        break;
    case 132:
        pBuf = resource_set_main(this, pFile_info, pBuf, 2);
        break;
    case 139:
        pBuf = resource_set_main(this, pFile_info, pBuf, 1);
        break;
    case 133:
    case 134:
    case 135:
    case 136:
        pBuf = resource_set_main(this, pFile_info, pBuf, 2);
        break;
    case 140:
        pBuf = resource_set_main(this, pFile_info, pBuf, 1);
        break;
    case 141:
        switch (pFile_info->Id) {
        case 2:
            mpEvscr_data[mEvscr_data_cnt++] = pBuf;
            pBuf += pFile_info->Size;
            break;
        case 0:
            mpEvcam_data[mEvcam_data_cnt++] = (unsigned int *)pBuf;
            pBuf += pFile_info->Size;
            break;
        case 1:
            pBuf = resource_set_main(this, pFile_info, pBuf, 2);
            break;
        }
        break;
    case 153:
        mpStream_data[mStream_data_cnt++] = (unsigned int *)pBuf;
        pBuf += pFile_info->Size;
        break;
    case 137:
        code_entry(Em_ctrlcode_man, pBuf, pFile_info->Group, pFile_info->Id, pFile_info->Type, 1);
        break;
    case 138:
        code_entry(Em_ctrlcode_man, pBuf, pFile_info->Group, pFile_info->Id, pFile_info->Type, 0);
        break;
    case 142:
        FUN_002a7600(Pos_info_man, pBuf, pFile_info->Group, pFile_info->Id, pFile_info->Type);
        break;
    case 146:
        seq_entry(Mess_seq, (unsigned int *)pBuf, pFile_info->Type);
        pBuf += pFile_info->Size;
        break;
    case 148:
        if (!pFile_info->Group)
            pFile_info->Id = DAT_004be338;
        pInfo = &mFacial_data[mFacial_data_cnt];
        if (mFacial_data_cnt < 16) {
            mFacial_data_cnt++;
            pInfo->mGroup = pFile_info->Group;
            pInfo->mId = pFile_info->Id;
            pInfo->mType = pFile_info->Type;
            pInfo->mpRes = pBuf;
            pBuf += pFile_info->Size;
        }
        break;
    case 149:
        entry_clo(Mimeseq_man, pBuf, pFile_info->Group, pFile_info->Id, pFile_info->Type);
        break;
    case 150:
        pMdr_info = search(Mdr_man, pFile_info->Group, pFile_info->Id, pFile_info->Type);
        pMdr_info->pChain = (CHAIN_HEAD *)pBuf;
        pBuf += pFile_info->Size;
        break;
    case 156:
        pRes_buf = DAT_005585cc;
        if (pRes_buf) {
            FUN_00125ba0(pRes_buf, pBuf, pFile_info->Size);
            icon_adr_set(Saveload, pRes_buf, pFile_info->Size);
            DAT_005585cc = pRes_buf + ((pFile_info->Size + 15) & ~15);
        }
        break;
    case 154:
        switch (pFile_info->Group) {
        case 18:
            switch (pFile_info->Id) {
            case 2:
                if (pFile_info->Type != DAT_00551404)
                    break;
                anime_data_set(Cockpit, pBuf, pFile_info->Size);
                break;
            case 8:
                if (pFile_info->Type != DAT_00551404)
                    break;
                anime_salvo_data_set(Cockpit, pBuf, pFile_info->Size);
                break;
            }
            break;
        case 19:
            switch (pFile_info->Id) {
            case 1:
                if (pFile_info->Type != DAT_00551404)
                    break;
                anime_moji_data_set(Cockpit, pBuf, pFile_info->Size);
                break;
            case 2:
                anime_item_data_set(Cockpit, pBuf, pFile_info->Size);
                break;
            case 0:
                break;
            }
            break;
        case 35:
            switch (pFile_info->Id) {
            case 10:
                pSym_buf = (unsigned char *)system_work_malloc(System, pFile_info->Size, 16);
                if (!pSym_buf)
                    break;
                FUN_00125ba0(pSym_buf, pBuf, pFile_info->Size);
                anm_data_set(DAT_00555814, pSym_buf);
                pSym_tex_handle = get_tex_handle(Vram, 0, 2595);
                if (pSym_tex_handle)
                    tex_data_set(DAT_00555814, pSym_tex_handle);
                break;
            case 2:
                pRes_buf = (unsigned char *)system_work_malloc(System, pFile_info->Size, 16);
                FUN_00125ba0(pRes_buf, pBuf, pFile_info->Size);
                anm_data_set(Anm_obj, pRes_buf);
                break;
            case 12:
                pRes_buf = DAT_005557f4;
                FUN_00125ba0(pRes_buf, pBuf, pFile_info->Size);
                anm_data_set(DAT_005557e0, pRes_buf);
                DAT_005557f4 = pRes_buf + pFile_info->Size;
                break;
            case 13:
                pRes_buf = DAT_00568814;
                FUN_00125ba0(pRes_buf, pBuf, pFile_info->Size);
                anm_data_set(Biography, pRes_buf);
                DAT_00568814 = pRes_buf + pFile_info->Size;
                break;
            case 16:
            case 17:
                pRes_buf = DAT_0056a2e4;
                FUN_00125ba0(pRes_buf, pBuf, pFile_info->Size);
                anm_data_set(Anm_obj2, pRes_buf);
                DAT_0056a2e4 = pRes_buf + pFile_info->Size;
                break;
            }
            break;
        case 16:
            switch (pFile_info->Id) {
            case 12:
                pSym_tex_handle = get_tex_handle(Vram, 0, 3088);
                if (!pSym_tex_handle)
                    break;
                pRes_buf = (unsigned char *)system_work_malloc(System, pFile_info->Size, 16);
                FUN_00125ba0(pRes_buf, pBuf, pFile_info->Size);
                DAT_004f0830 = system_work_malloc(System, 4012, 16);
                anm_data_set(DAT_004f0830, pRes_buf);
                tex_data_set(DAT_004f0830, pSym_tex_handle);
                break;
            case 13:
                data_set_heap(Palselect_task, pBuf, pFile_info->Size);
                break;
            case 24:
                FUN_00140500(Title_task, pBuf, pFile_info->Size);
                break;
            case 25:
                if (pFile_info->Type != DAT_00551404)
                    break;
                data_set_heap2(Title_task, pBuf, pFile_info->Size);
                break;
            }
            break;
        default:
            FUN_00126f60(DAT_00498c60, pFile_info->Id);
            break;
        }
        break;
    case 193:
        load(EffAnim, pBuf, pFile_info->Group + ((pFile_info->Type << 16) + (pFile_info->Id << 8)),
             ((unsigned char *)&pFile_info->Custom32)[0], ((unsigned char *)&pFile_info->Custom32)[1],
             ((unsigned char *)&pFile_info->Custom32)[2]);
        pBuf += pFile_info->Size;
        break;
    case 151:
        switch (pFile_info->Group) {
        case 18:
            if (pFile_info->Type != DAT_00551404)
                break;
            pFile_info->Type = 0;
            switch (pFile_info->Id) {
            case 5:
                anime_chariot_data_set(Cockpit, pBuf, pFile_info->Size);
                break;
            case 6:
                anime_boss_data_set(Cockpit, pBuf, pFile_info->Size);
                break;
            case 7:
                anime_chariot_moji_data_set(Cockpit, pBuf, pFile_info->Size);
                break;
            }
            pBuf += pFile_info->Size;
            break;
        case 35:
            switch (pFile_info->Id) {
            case 0:
                anm_data_set(DAT_00555810, pBuf);
                break;
            case 6:
                break;
            case 3:
                FUN_0030b900(Shop, pBuf);
                break;
            case 8:
                FUN_00350d90(Briefing_memo, pBuf, pFile_info->Size);
                break;
            case 5:
                anm_data_set(DAT_00555988, pBuf);
                break;
            case 18:
                anm_data_set(DAT_0055598c, pBuf);
                break;
            case 7:
                anm_data_set(DAT_00555628, pBuf);
                break;
            case 14:
                anm_data_set(DAT_00568d78, pBuf);
                break;
            case 16:
            case 17:
                anm_data_set(DAT_0056a2e8, pBuf);
                break;
            case 15:
                anm_data_set(DAT_0056931c, pBuf);
                break;
            }
            pBuf += pFile_info->Size;
            break;
        case 16:
            switch (pFile_info->Id) {
            case 98:
                FUN_00336ae0(Briefing_task, pBuf);
                break;
            case 116:
                FUN_00348df0(Story_task, pBuf);
                break;
            case 129:
                FUN_003ddb90(Result_task, pBuf);
                break;
            case 68:
                FUN_00311a80(Complete_demo, pBuf);
                break;
            }
            pBuf += pFile_info->Size;
            break;
        default:
            FUN_00126f60(DAT_00498c90, pFile_info->Id);
            break;
        }
        break;
    case 157:
        switch (pFile_info->Id) {
        case 6:
            switch (pFile_info->Type) {
            case 16:
                if (!(Snd.mPal50_load & 1))
                    goto end;
                break;
            case 192:
                if (!(Snd.mPal50_load & 2))
                    goto end;
                break;
            case 216:
                if (!(Snd.mPal50_load & 4))
                    goto end;
                break;
            }
            break;
        case 11:
            switch (pFile_info->Type) {
            case 83:
                if (!(Snd.mPal50_load & 8))
                    goto end;
                break;
            case 85:
                if (!(Snd.mPal50_load & 0x10))
                    goto end;
                break;
            case 86:
                if (!(Snd.mPal50_load & 0x20))
                    goto end;
                break;
            case 176:
                if (!(Snd.mPal50_load & 0x40))
                    goto end;
                break;
            }
            break;
        case 12:
            if (pFile_info->Type == 82 && !(Snd.mPal50_load & 0x80))
                goto end;
            break;
        }
        SND_LOAD()
        break;
    }
end:
    return pBuf;
}

#endif
