// Recovered from c_pause_menu.cpp: main at 0x349390, 5480 bytes.
// classPAUSE_MENU::main, full pause menu state machine; area_type_get inline, shared ret=-1 after restart if/else

#ifndef RECOVERED_MAIN_CPP
#define RECOVERED_MAIN_CPP

// classPAUSE_MENU::main at 0x349390 (c_pause_menu.cpp)

class _PAUSE_MENU_TBL {
public:
    signed char menu_id;
    signed char pad[3];
};

class classPAUSE_MENU {
public:
    unsigned char mSub_rno0;
    unsigned char mSub_rno1;
    unsigned char mSub_rno2;
    signed char mRestart_type;
    unsigned char mTrans_flag;
    unsigned char mSelect_no;
    unsigned char mMenu_num;
    signed char mMenu_pos_d;
    unsigned char mSalvo_disp_flag;
    unsigned char mCockpit_disp_flag;
    short mTimer;
    unsigned char *mpData_buf_adr;
    _PAUSE_MENU_TBL *mpMenu_tbl;

    int main(int);
};

extern unsigned int DAT_004bd318;
extern unsigned int DAT_00552230;
extern unsigned int DAT_004ea16c;
extern unsigned int DAT_004ea168;
extern unsigned char DAT_004ea14b;
extern unsigned char DAT_004be318;
extern unsigned short DAT_004be338;
extern unsigned char DAT_004be33a;
extern unsigned char DAT_004be2f8;
extern unsigned char DAT_004be2f9;
extern unsigned char DAT_004be2fa;
extern short DAT_004f573e;
extern unsigned char DAT_00551413;
extern unsigned char DAT_0055140f;
extern short DAT_00552678;
extern short DAT_0055267a;
extern short DAT_004be2e4;
extern unsigned short DAT_004be2ea;
extern short DAT_004be31a;
extern void * DAT_005510f4;

extern char Pad[];
extern char Fade[];
extern char Task[];
extern char Briefing_memo[];
extern char Message[];
extern char Bgm[];
extern char Savedata[];
extern char Status[];
extern char Enemy_man[];
extern char Weapon_man[];
extern char Map[];
extern char Salvo_list[];
extern char Anm_sub[];
extern char Vram[];
extern char Resource[];
extern char Anm_obj[];
extern char Biography[];
extern char Config[];
extern char Album[];

extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" int input_data(void *, int, unsigned int, unsigned int, int, int, int, unsigned char, unsigned int);
extern "C" int fade_out(void *, unsigned short, unsigned int, unsigned int, unsigned char, unsigned int);
extern "C" int fade_in(void *, unsigned short, unsigned int, unsigned int, unsigned char, unsigned int);
extern "C" unsigned int fade_check(void *);
extern "C" unsigned int status(void *, unsigned int);
extern "C" void suspend(void *, unsigned int);
extern "C" void signal(void *, unsigned int);
extern "C" void data_load(void *);
extern "C" int init(void *);
extern "C" int FUN_00350b40(void *);
extern "C" int exit(void *);
extern "C" void set(void *, unsigned short, unsigned char, unsigned int);
extern "C" void secall_clear(void);
extern "C" void bgm_play_end_all(void *, int, float);
extern "C" int bgm_play_ck_all(void *);
extern "C" void pl_change(void *, unsigned char, unsigned char);
extern "C" void Load_RestartData(void *);
extern "C" short get_scene_no(void *, unsigned short);
extern "C" void world_init(void *);
extern "C" void FUN_00308930(void *);
extern "C" void all_area_resume(void *);
extern "C" void FUN_002ff5e0(void *);
extern "C" int FUN_002ff530(void *);
extern "C" void FUN_002ff360(void *);
extern "C" void FUN_002fda40(void *, int);
extern "C" void FUN_002fd770(void *);
extern "C" int FUN_002fd610(void *);
extern "C" void FUN_002fd500(void *);
extern "C" void frame_free(void *, unsigned int);
extern "C" void frame_init(void *, unsigned int);
extern "C" int subscreen_data_load(void *, void *, unsigned char, unsigned char);
extern "C" void * get_tex_handle(void *, unsigned char, unsigned int);
extern "C" int tex_data_set(void *, void *);
extern "C" void data_init(void *);
extern "C" void FUN_003e4440(void *);
extern "C" void FUN_003e4340(void *);
extern "C" int FUN_003e4290(void *);
extern "C" void FUN_003e41f0(void *);
extern "C" void FUN_002fc250(void *);
extern "C" int FUN_002fb440(void *);
extern "C" void FUN_002fb3e0(void *);
extern "C" void FUN_003edbf0(void *, int);
extern "C" int FUN_003edb70(void *);
extern "C" void FUN_003edb50(void *);
extern "C" void queue_update(void *, int, int);

#define MESS_FLAG (DAT_0055140f ? 3 : 0)
#define FADE_IN() fade_in(Fade, 10, 0, 0, 255, 0xfffffd)
#define FADE_OUT() fade_out(Fade, 10, 0, 0, 255, 0xfffffd)

static inline unsigned char area_type_get(void)
{
    bool flag = true;
    int type = (DAT_004be338 >> 4) & 0xf;
    if (type != 0 && type != 3)
        flag = false;
    return flag ? 0 : (type == 1 ? 1 : 2);
}

int classPAUSE_MENU::main(int)
{
    int ret;
    unsigned int trg;
    unsigned char sel;
    void * pTex;

    trg = DAT_004bd318;
    ret = 0;
    switch (mSub_rno0) {
    case 0:
        switch (mSub_rno1) {
        case 0:
            mSub_rno1++;
            mSalvo_disp_flag = (DAT_00552230 & 0x2000000) != 0;
            mCockpit_disp_flag = (DAT_004ea16c & 0x4000) != 0;
            DAT_004ea16c |= 0x4000;
            mTrans_flag = 1;
            se_call(0x7000400, (unsigned int)this, 0, 0, 0, 0);
        case 1:
            mMenu_pos_d--;
            if (mMenu_pos_d > 0)
                break;
            mSub_rno0++;
            mSub_rno1 = 0;
            mMenu_pos_d = 0;
            break;
        }
        break;
    case 1:
        switch (mSub_rno1) {
        case 0:
            mTrans_flag = 1;
            sel = mSelect_no;
            mSelect_no = input_data(Pad, sel, 16, 32, mMenu_num - 1, 0, 1, 0, 0);
            if (sel != mSelect_no)
                se_call(0x3000400, (unsigned int)this, 0, 0, 0, 0);
            if (trg & 0x42) {
                mSelect_no = 0;
                mSub_rno0++;
                mSub_rno1 = 0;
                break;
            }
            if (!(trg & 1))
                break;
            switch (mpMenu_tbl[mSelect_no].menu_id) {
            case 0:
            case 1:
            case 3:
                mSub_rno0++;
                mSub_rno1 = 0;
                break;
            default:
                se_call(0x4000400, (unsigned int)this, 0, 0, 0, 0);
                FADE_OUT();
                mSub_rno1++;
                break;
            }
            break;
        case 1:
            if (fade_check(Fade))
                break;
            mSub_rno0++;
            mSub_rno1 = 0;
            break;
        }
        break;
    case 2:
        switch (mpMenu_tbl[mSelect_no].menu_id) {
        case 0:
            switch (mSub_rno1) {
            case 0:
                mSub_rno1++;
                se_call(0x8000400, (unsigned int)this, 0, 0, 0, 0);
                mTrans_flag = 1;
            case 1:
                mMenu_pos_d++;
                if (mMenu_pos_d < 4)
                    break;
                mSub_rno0++;
                mSub_rno1 = 0;
                mMenu_pos_d = 4;
                ret = -1;
                break;
            }
            break;
        case 4:
            switch (mSub_rno1) {
            case 0:
                mSub_rno1++;
                mTrans_flag = 0;
                FADE_IN();
                if (status(Task, 1))
                    suspend(Task, 1);
                data_load(Briefing_memo);
                init(Briefing_memo);
                break;
            case 1:
                mTrans_flag = 2;
                if (!FUN_00350b40(Briefing_memo))
                    break;
                DAT_004ea14b = 1;
                mSub_rno1++;
                FADE_OUT();
                exit(Briefing_memo);
                break;
            case 2:
                mTrans_flag = 0;
                if (fade_check(Fade))
                    break;
                mSub_rno1++;
                mTrans_flag = 1;
                DAT_004ea14b = 0;
                FADE_IN();
                if (status(Task, 1))
                    signal(Task, 1);
                break;
            case 3:
                if (fade_check(Fade))
                    break;
                mSub_rno0 = 1;
                mSub_rno1 = 0;
                break;
            }
            break;
        case 1:
            mTrans_flag = 1;
            switch (mSub_rno1) {
            case 0:
                mTrans_flag = 1;
                se_call(0x4000400, (unsigned int)this, 0, 0, 0, 0);
                mSub_rno1++;
                switch (DAT_004be318) {
                case 0:
                    if (area_type_get() == 0)
                        set(Message, 815, MESS_FLAG, 0);
                    else
                        set(Message, 828, MESS_FLAG, 0);
                    break;
                case 6:
                    set(Message, 825, MESS_FLAG, 0);
                    break;
                default:
                    set(Message, 819, MESS_FLAG, 0);
                    break;
                }
                break;
            case 1:
                if (DAT_004f573e == 7) {
                    secall_clear();
                    if (DAT_004ea16c & 0x800)
                        break;
                    mSub_rno1++;
                    DAT_004be2fa = 1;
                    DAT_004ea16c |= 0x800;
                    switch (DAT_004be318) {
                    case 1:
                        DAT_004be2f8 = 13;
                        DAT_004be2f9 = 2;
                        break;
                    case 2:
                        DAT_004be2f8 = 13;
                        DAT_004be2f9 = 3;
                        break;
                    case 3:
                        DAT_004be2f8 = 13;
                        DAT_004be2f9 = 4;
                        break;
                    case 4:
                        DAT_004be2f8 = 13;
                        DAT_004be2f9 = 5;
                        break;
                    case 5:
                        DAT_004be2f8 = 13;
                        DAT_004be2f9 = 6;
                        break;
                    case 6:
                        DAT_004be2f8 = 9;
                        break;
                    case 0:
                    default:
                        DAT_004be2f8 = 0;
                        DAT_00551413 &= 0xd1;
                        break;
                    }
                    ret = -1;
                } else if (DAT_004f573e == 8) {
                    mSub_rno0 = 1;
                    mSub_rno1 = 0;
                }
                break;
            }
            break;
        case 3:
            mTrans_flag = 1;
            switch (mSub_rno1) {
            case 0:
                mTrans_flag = 1;
                se_call(0x4000400, (unsigned int)this, 0, 0, 0, 0);
                mSub_rno1++;
                mSub_rno2 = 0;
                switch (DAT_004be318) {
                case 0:
                case 6:
                    if (area_type_get() == 0)
                        set(Message, 816, MESS_FLAG, 0);
                    else
                        set(Message, 817, MESS_FLAG, 0);
                    break;
                default:
                    set(Message, 818, MESS_FLAG, 0);
                    break;
                }
                break;
            case 1:
                if (DAT_004f573e == 7) {
                    secall_clear();
                    if (DAT_004ea16c & 0x800)
                        break;
                    mSub_rno1++;
                    mSub_rno2 = 0;
                    mTimer = 90;
                    bgm_play_end_all(Bgm, 1, 1.0f);
                    if (mSalvo_disp_flag)
                        DAT_00552230 |= 0x2000000;
                    else
                        DAT_00552230 &= ~0x2000000;
                    if (mCockpit_disp_flag)
                        DAT_004ea16c |= 0x4000;
                    else
                        DAT_004ea16c &= ~0x4000;
                } else if (DAT_004f573e == 8) {
                    mSub_rno0 = 1;
                    mSub_rno1 = 0;
                }
                break;
            case 2:
                mTrans_flag = 0;
                if (bgm_play_ck_all(Bgm)) {
                    if (mTimer-- >= 0)
                        break;
                }
                pl_change(Status, *(unsigned char *)&DAT_004be338, DAT_004be33a);
                DAT_00552678 = -1;
                DAT_0055267a = -1;
                if (mRestart_type == 0) {
                    Load_RestartData(Savedata);
                    DAT_004be2e4 = get_scene_no(Status, DAT_004be2ea);
                    world_init(Enemy_man);
                    FUN_00308930(Weapon_man);
                    all_area_resume(Map);
                    if (DAT_004be318 == 1)
                        DAT_004be31a = 0;
                    DAT_004ea16c |= 0x1000000;
                } else {
                    DAT_004be2fa = 0;
                    DAT_004ea16c |= 0x800;
                    DAT_004be2f8 = 8;
                }
                ret = -1;
                break;
            }
            break;
        case 8:
            switch (mSub_rno1) {
            case 0:
                mSub_rno1++;
                mTrans_flag = 2;
                FADE_IN();
                if (status(Task, 1))
                    suspend(Task, 1);
                FUN_002ff5e0(Salvo_list);
                break;
            case 1:
                mSub_rno1++;
            case 2:
                if (!FUN_002ff530(Salvo_list))
                    break;
                mSub_rno1++;
                FUN_002ff360(Salvo_list);
                mTrans_flag = 1;
                FADE_IN();
                if (status(Task, 1))
                    signal(Task, 1);
                break;
            case 3:
                if (fade_check(Fade))
                    break;
                mSub_rno0 = 1;
                mSub_rno1 = 0;
                break;
            }
            break;
        case 6:
            switch (mSub_rno1) {
            case 0:
                mSub_rno1++;
                mTrans_flag = 2;
                FADE_IN();
                if (status(Task, 1))
                    suspend(Task, 1);
                FUN_002fda40(Anm_sub, -1);
                FUN_002fd770(Anm_sub);
                break;
            case 1:
                FUN_002fd610(Anm_sub);
                if (fade_check(Fade))
                    break;
                mSub_rno1++;
                break;
            case 2:
                if (!FUN_002fd610(Anm_sub))
                    break;
                mSub_rno1++;
                FADE_OUT();
                break;
            case 3:
                if (fade_check(Fade))
                    break;
                mSub_rno1++;
                mTrans_flag = 1;
                if (status(Task, 1))
                    signal(Task, 1);
                break;
            case 4:
                mSub_rno0 = 1;
                mSub_rno1 = 0;
                FUN_002fd500(Anm_sub);
                DAT_004ea168 &= ~0x10000;
                frame_free(Vram, 8);
                frame_init(Vram, 8);
                subscreen_data_load(Resource, DAT_005510f4, 2, 0);
                pTex = get_tex_handle(Vram, 8, 547);
                if (pTex)
                    tex_data_set(Anm_obj, pTex);
                FADE_IN();
                break;
            }
            break;
        case 7:
            switch (mSub_rno1) {
            case 0:
                mSub_rno1++;
                mTrans_flag = 0;
                data_init(Biography);
                FUN_003e4440(Biography);
                FUN_003e4340(Biography);
                break;
            case 1:
                mSub_rno1++;
                FADE_IN();
                if (status(Task, 1))
                    suspend(Task, 1);
                mTrans_flag = 2;
                break;
            case 2:
                if (!FUN_003e4290(Biography))
                    break;
                mSub_rno1++;
                DAT_004ea14b = 1;
                break;
            case 3:
                mSub_rno1++;
                FUN_003e41f0(Biography);
                FADE_OUT();
                mTrans_flag = 0;
            case 4:
                if (fade_check(Fade))
                    break;
                if (status(Task, 1))
                    signal(Task, 1);
                FADE_IN();
                DAT_004ea14b = 0;
                mSub_rno0 = 1;
                mSub_rno1 = 0;
                mTrans_flag = 1;
                break;
            }
            break;
        case 2:
            switch (mSub_rno1) {
            case 0:
                mSub_rno1++;
                mTrans_flag = 0;
                FUN_002fc250(Config);
                FADE_IN();
                if (status(Task, 1))
                    suspend(Task, 1);
                break;
            case 1:
                mTrans_flag = 2;
                if (!FUN_002fb440(Config))
                    break;
                mSub_rno1 = 4;
                FUN_002fb3e0(Config);
                DAT_004ea14b = 0;
                FADE_IN();
                mTrans_flag = 1;
                if (status(Task, 1))
                    signal(Task, 1);
                break;
            case 2:
                mSub_rno1++;
                mTrans_flag = 0;
                FUN_002fb3e0(Config);
            case 3:
                if (fade_check(Fade))
                    break;
                mSub_rno1++;
                DAT_004ea14b = 0;
                FADE_IN();
                mTrans_flag = 1;
                if (status(Task, 1))
                    signal(Task, 1);
                break;
            case 4:
                if (fade_check(Fade))
                    break;
                mSub_rno0 = 1;
                mSub_rno1 = 0;
                mTrans_flag = 1;
                break;
            }
            break;
        case 5:
            switch (mSub_rno1) {
            case 0:
                mSub_rno1++;
                mTrans_flag = 2;
                FADE_IN();
                if (status(Task, 1))
                    suspend(Task, 1);
                if (DAT_004be318 == 0)
                    FUN_003edbf0(Album, 0);
                else
                    FUN_003edbf0(Album, 1);
                break;
            case 1:
                mSub_rno1++;
            case 2:
                if (!FUN_003edb70(Album))
                    break;
                mSub_rno1++;
                FUN_003edb50(Album);
                mTrans_flag = 1;
                FADE_IN();
                if (status(Task, 1))
                    signal(Task, 1);
                break;
            case 3:
                if (fade_check(Fade))
                    break;
                mSub_rno0 = 1;
                mSub_rno1 = 0;
                break;
            }
            break;
        }
        break;
    }
    {
        int reset = 0;
        if (DAT_004ea16c & 0x800)
            reset = 1;
        if (reset) {
            queue_update(Message, -1, 255);
            ret = -1;
        }
    }
    if (ret) {
        if (mSalvo_disp_flag)
            DAT_00552230 |= 0x2000000;
        else
            DAT_00552230 &= ~0x2000000;
        if (mCockpit_disp_flag)
            DAT_004ea16c |= 0x4000;
        else
            DAT_004ea16c &= ~0x4000;
    }
    return ret;
}

#endif
