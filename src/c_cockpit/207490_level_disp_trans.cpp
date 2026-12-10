// Recovered from c_cockpit.cpp: level_disp_trans at 0x207490, 5680 bytes.
// Fable clean C

// classCOCKPIT::level_disp_trans at 0x207490, 5680 bytes (c_cockpit.cpp).

#ifndef RECOVERED_LEVEL_DISP_TRANS_CPP
#define RECOVERED_LEVEL_DISP_TRANS_CPP

class classANM_SPR;
class classPRIM_OT;
class classSYSTEM;
class classTEX_HANDLE;
class classVRAM;
class classWORK_MAN;

typedef int sceVu0IVECTOR[4] __attribute__((aligned(16)));

class classPLAYER {
public:
    unsigned char _pad_0[2];
    unsigned char mId;             // +0x2
};

class classSALVO_CHECK {
public:
    unsigned char _pad_0[0x714];
    short mChain_timer;
    short chain_timer_get(void) { return mChain_timer; }
    short chain_timer_max_get(void);
};

struct SPRT_UV {
    unsigned int Tag;               // +0x00
    unsigned int Attribute;         // +0x04
    unsigned int Rgba;              // +0x08
    unsigned char _pad_c[3];
    unsigned char Fix;              // +0x0f
    classTEX_HANDLE * pTex_handle;  // +0x10
    unsigned short Pix_no;          // +0x14
    unsigned short Clut_no;         // +0x16
    unsigned int Uv0;               // +0x18
    unsigned int Uv1;               // +0x1c
    unsigned int Xy0;               // +0x20
    unsigned int Z0;                // +0x24
    unsigned int Wh;                // +0x28
    unsigned int reserved;          // +0x2c
};

struct POLY_FT4_UV {
    unsigned int Tag;               // +0x00
    unsigned int Attribute;         // +0x04
    unsigned int Rgba;              // +0x08
    unsigned char _pad_c[3];
    unsigned char Fix;              // +0x0f
    classTEX_HANDLE * pTex_handle;  // +0x10
    unsigned short Pix_no;          // +0x14
    unsigned short Clut_no;         // +0x16
    unsigned int Uv0;               // +0x18
    unsigned int Uv1;               // +0x1c
    unsigned int Xy0;               // +0x20
    unsigned int Z0;                // +0x24
    unsigned int Xy1;               // +0x28
    unsigned int Z1;                // +0x2c
    unsigned int Uv2;               // +0x30
    unsigned int Uv3;               // +0x34
    unsigned int Xy2;               // +0x38
    unsigned int Z2;                // +0x3c
    unsigned int Xy3;               // +0x40
    unsigned int Z3;                // +0x44
};

struct POLY_F4 {
    unsigned int Tag;               // +0x00
    unsigned int Attribute;         // +0x04
    unsigned int Rgba;              // +0x08
    unsigned char _pad_c[3];
    unsigned char Fix;              // +0x0f
    unsigned int Xy0;               // +0x10
    unsigned int Z0;                // +0x14
    unsigned int Xy1;               // +0x18
    unsigned int Z1;                // +0x1c
    unsigned int Xy2;               // +0x20
    unsigned int Z2;                // +0x24
    unsigned int Xy3;               // +0x28
    unsigned int Z3;                // +0x2c
};

struct REG {
    unsigned int Tag;
    unsigned int Attribute;
    unsigned long Reg;
};

class classCOCKPIT {
public:
    unsigned char _pad_0[0x4434];
    unsigned short mSalvo_id;       // +0x4434
    unsigned short mProduct_salvo_id; // +0x4436
    int mProduct_salvo_timer;       // +0x4438
    int mSalvo_disp_timer;          // +0x443c
    int mAppeal_disp_timer;         // +0x4440
    unsigned char _pad_4444[4];
    int mDisp_total_salvo;          // +0x4448
    int mDisp_salvo;                // +0x444c
    int mDisp_combo;                // +0x4450
    unsigned char _pad_4454[4];
    int mMeter;                     // +0x4458
    int mMeter_max;                 // +0x445c
    int mMeter_rgba;                // +0x4460
    int mMeter_brink_timer;         // +0x4464
    unsigned char _pad_4468[0x4494 - 0x4468];
    unsigned short mDisp_x_hosei;   // +0x4494
    unsigned char mSuper;           // +0x4496
    int level_disp_trans(void);
};

extern unsigned char DAT_004b1c48 __attribute__((section(".sdata")));
extern unsigned char DAT_004b1c44 __attribute__((section(".sdata")));
extern int DAT_004e69e0;
extern int DAT_004ffb00;
extern int DAT_00502a04;
extern int DAT_00500aac;
extern int DAT_004f0800;
extern int DAT_004ea140;
extern int DAT_004ecd50;
extern classSALVO_CHECK DAT_0055fd00;
extern unsigned int DAT_004ea16c;
extern unsigned int DAT_004ea170;
extern unsigned int DAT_00552230;
extern short DAT_004f5742;
extern unsigned char DAT_004ff574;
extern unsigned char DAT_0055140f;
extern unsigned char DAT_00551404;
extern SPRT_UV * DAT_004ecd3c;
extern classTEX_HANDLE * DAT_004ff8d0;
extern unsigned int DAT_004ec270;
extern short DAT_00560414;

#define super_mode DAT_004b1c48
#define attention_count DAT_004b1c44

extern "C" classPLAYER * get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" int spr_gp_disp(classANM_SPR *, unsigned int, unsigned int, int, int, int, int, unsigned int, int, int, unsigned short);
extern "C" void entry(classPRIM_OT *, void *, unsigned int);
extern "C" int get_spr_gp_size(classANM_SPR *, int *, unsigned int, unsigned int, int);
extern "C" int entry_new_salvo_name(classCOCKPIT *, unsigned char, unsigned char);
extern "C" void * packet_malloc(classSYSTEM *, unsigned int);
extern "C" classTEX_HANDLE * get_tex_handle(classVRAM *, unsigned char, unsigned int);

inline int get_lang(void)
{
    if (!DAT_0055140f) {
        return DAT_00551404 == 2 ? 1 : DAT_00551404;
    }
    return 2;
}

#define SALVO_ID (mSalvo_id & 0xff)
#define NUM_SPR ((classANM_SPR *)&DAT_004ffb00)
#define NAME_SPR ((classANM_SPR *)&DAT_00502a04)

#define BACK_FRAME(x, y, w)                                                 \
    {                                                                       \
        pSprt = DAT_004ecd3c;                                               \
        pSprt->Tag = 0x80000000;                                            \
        pSprt->Attribute = 0x20280356;                                      \
        pSprt->Rgba = 0x404f4f4f;                                           \
        pSprt->Xy0 = (((x) + 1792) << 4 & 0xffff) | (((y) * 2 + 3877) << 19); \
        pSprt->Z0 = 0xfffff9;                                               \
        pSprt->Wh = ((w) << 4) | 0x300000;                                  \
        pSprt->Uv0 = 0x1e00030;                                             \
        pSprt->Uv1 = 0x2300050;                                             \
        pSprt->pTex_handle = DAT_004ff8d0;                                  \
        pSprt->Pix_no = 0;                                                  \
        pSprt->Clut_no = 0;                                                 \
        pSprt->Attribute |= 100 << 11;                                      \
        pSprt->Fix = 64;                                                    \
        entry((classPRIM_OT *)&DAT_004f0800, pSprt, 1);                     \
        DAT_004ecd3c = pSprt + 1;                                           \
    }

int classCOCKPIT::level_disp_trans(void)
{
    int str_pos_x = 0;
    sceVu0IVECTOR moji_size;
    unsigned char total_size = 0;
    unsigned char disp_number;
    unsigned char disp_id;
    unsigned char i;
    unsigned int number = 0;
    unsigned char salvo_num_posx_tbl[10] = {16, 16, 16, 16, 16, 16, 16, 16, 16, 16};
    unsigned char salvo_num_posy_tbl[10] = {1, 1, 1, 0, 0, 0, 1, 0, 1, 0};
    signed char posx_hosei[10] = {0, 0, 0, 1, 0, 0, 0, 0, 0, 0};
    unsigned int rgb;
    int test_y_hosei;
    int keep_total_size;
    unsigned char skip_flag;
    SPRT_UV * pSprt;
    classPLAYER * pPl;
    unsigned short x_hosei;

    pPl = get_pl_work_adr((classWORK_MAN *)&DAT_004e69e0, 0, 0);
    if (DAT_004ea16c & 0x4000) return 0;
    if (!(DAT_00552230 & 0x2000000)) return 0;
    if (DAT_004ea16c & 0x40000000) return 0;
    if (DAT_004f5742) return 0;
    switch (super_mode = DAT_004ff574) {
    case 4:
        mMeter_brink_timer += 8;
        mMeter_brink_timer = (unsigned char)mMeter_brink_timer;
        rgb = 128 - mMeter_brink_timer;
        mMeter_rgba = (int)(((int)rgb < 0) ? -rgb : rgb) + 64;
        mMeter_rgba = mMeter_rgba | ((mMeter_rgba << 23) | ((mMeter_rgba << 8) | (mMeter_rgba << 16)));
        break;
    case 3:
    case 2:
    case 1:
    case 0:
        mMeter_rgba = 0x80808080;
        mMeter_brink_timer = 0;
        break;
    }
    if (mSalvo_disp_timer > 0) {
        if (mSalvo_disp_timer == 300) {
            se_call(0x10000400, 0x8888, 0, 0, 0, 0);
            mSalvo_disp_timer--;
        }
        if (pPl->mId == 3 || pPl->mId == 10) {
            test_y_hosei = -100;
        } else {
            test_y_hosei = -110;
        }
        if (mDisp_combo > 10) {
            number = mDisp_combo - 9;
            total_size = 0;
            switch ((unsigned char)get_lang()) {
            case 1:
            case 2:
                x_hosei = 0;
                break;
            case 4:
                x_hosei = 0;
                break;
            case 5:
                x_hosei = 0;
                break;
            case 6:
                x_hosei = 7;
                break;
            case 7:
                x_hosei = 0;
                break;
            case 8:
                x_hosei = 0;
                break;
            }
            for (i = 0; i < 5; i++) {
                disp_number = number % 10;
                disp_id = disp_number == 0 ? 45 : disp_number + 35;
                total_size += (unsigned char)(salvo_num_posx_tbl[disp_number] - posx_hosei[disp_number]);
                str_pos_x = total_size + 512 - mDisp_x_hosei;
                if (str_pos_x < 498 - (total_size + 64)) str_pos_x = 498 - (total_size + 64);
                spr_gp_disp(NUM_SPR, disp_id, 20, (str_pos_x - x_hosei) << 4, (salvo_num_posy_tbl[disp_number] + 160 + test_y_hosei) << 5, 0xfffff9, 2, 0x807f7f7f, 256, 256, 0);
                if (!(number /= 10)) break;
            }
            BACK_FRAME(str_pos_x, salvo_num_posy_tbl[disp_number] + 160 + test_y_hosei, total_size + 64);
            str_pos_x = 563 - mDisp_x_hosei;
            if (str_pos_x < 467) str_pos_x = 467;
            get_spr_gp_size(NUM_SPR, moji_size, 90, 0, -1);
            spr_gp_disp(NUM_SPR, 90, 20, str_pos_x << 4, (test_y_hosei + 160) << 5, 0xfffff9, 2, 0x807f7f7f, 256, 256, 0);
        }
        get_spr_gp_size(NAME_SPR, moji_size, SALVO_ID, 0, -1);
        str_pos_x = 512 - mDisp_x_hosei;
        if (str_pos_x < 502 - moji_size[2] * 12 / 16) str_pos_x = 502 - moji_size[2] * 12 / 16;
        switch (SALVO_ID) {
        case 81:
        case 82:
        case 153:
            rgb = 0x4040c0;
            break;
        case 7:
            rgb = 0x20e0e0;
            break;
        default:
            rgb = 0x7f7f7f;
            break;
        }
        spr_gp_disp(NAME_SPR, SALVO_ID, 20, str_pos_x << 4, (test_y_hosei + 172) << 5, 0xfffff9, 2, rgb | 0x80000000, 192, 192, 0);
        BACK_FRAME(str_pos_x, test_y_hosei + 172, moji_size[2] * 12 / 16);
        keep_total_size = 0;
        number = mDisp_salvo;
        for (i = 0; i < 5; i++) {
            keep_total_size += salvo_num_posx_tbl[(unsigned char)(number % 10)] - posx_hosei[(unsigned char)(number % 10)];
            if (!(number /= 10)) break;
        }
        get_spr_gp_size(NUM_SPR, moji_size, 25, 0, -1);
        moji_size[2] = moji_size[2] * 10 / 16;
        str_pos_x = 512 - mDisp_x_hosei;
        if (str_pos_x + keep_total_size < 447) str_pos_x = 447 - keep_total_size;
        number = mDisp_salvo;
        total_size = 0;
        skip_flag = 1;
        if (number >= 100000) number = 99999;
        disp_number = number / 10000;
        if (disp_number != 0) {
            skip_flag = 0;
            if (disp_number >= 10) disp_number = 9;
            disp_id = disp_number == 0 ? 45 : disp_number + 35;
            spr_gp_disp(NUM_SPR, disp_id, 20, (str_pos_x + total_size) << 4, (salvo_num_posy_tbl[disp_number] + 184 + test_y_hosei) << 5, 0xfffff9, 2, 0x807f7f7f, 304, 304, 0);
            total_size += (unsigned char)(salvo_num_posx_tbl[disp_number] - posx_hosei[disp_number]);
        }
        disp_number = number / 1000 % 10;
        if (!skip_flag || disp_number != 0) {
            skip_flag = 0;
            disp_id = disp_number == 0 ? 45 : disp_number + 35;
            spr_gp_disp(NUM_SPR, disp_id, 20, (str_pos_x + total_size) << 4, (salvo_num_posy_tbl[disp_number] + 184 + test_y_hosei) << 5, 0xfffff9, 2, 0x807f7f7f, 304, 304, 0);
            total_size += (unsigned char)(salvo_num_posx_tbl[disp_number] - posx_hosei[disp_number]);
        }
        disp_number = number / 100 % 10;
        if (!skip_flag || disp_number != 0) {
            skip_flag = 0;
            disp_id = disp_number == 0 ? 45 : disp_number + 35;
            spr_gp_disp(NUM_SPR, disp_id, 20, (str_pos_x + total_size) << 4, (salvo_num_posy_tbl[disp_number] + 184 + test_y_hosei) << 5, 0xfffff9, 2, 0x807f7f7f, 304, 304, 0);
            total_size += (unsigned char)(salvo_num_posx_tbl[disp_number] - posx_hosei[disp_number]);
        }
        disp_number = number / 10 % 10;
        if (!skip_flag || disp_number != 0) {
            skip_flag = 0;
            disp_id = disp_number == 0 ? 45 : disp_number + 35;
            spr_gp_disp(NUM_SPR, disp_id, 20, (str_pos_x + total_size) << 4, (salvo_num_posy_tbl[disp_number] + 184 + test_y_hosei) << 5, 0xfffff9, 2, 0x807f7f7f, 304, 304, 0);
            total_size += (unsigned char)(salvo_num_posx_tbl[disp_number] - posx_hosei[disp_number]);
        }
        disp_number = number % 10;
        disp_id = disp_number == 0 ? 45 : disp_number + 35;
        spr_gp_disp(NUM_SPR, disp_id, 20, (str_pos_x + total_size) << 4, (salvo_num_posy_tbl[disp_number] + 184 + test_y_hosei) << 5, 0xfffff9, 2, 0x807f7f7f, 304, 304, 0);
        total_size += (unsigned char)(salvo_num_posx_tbl[disp_number] - posx_hosei[disp_number]);
        BACK_FRAME(str_pos_x, salvo_num_posy_tbl[disp_number] + 184 + test_y_hosei, total_size + 53);
        str_pos_x = 535 - mDisp_x_hosei;
        if (str_pos_x < 478) str_pos_x = 478;
        spr_gp_disp(NUM_SPR, 25, 20, str_pos_x << 4, (test_y_hosei + 185) << 5, 0xfffff9, 2, 0x807f7f7f, 160, 160, 0);
        if ((mSalvo_id & 0xf00) && SALVO_ID != 7 && SALVO_ID != 79 && SALVO_ID != 28) {
            get_spr_gp_size(NAME_SPR, moji_size, 263, 0, -1);
            str_pos_x = 512 - mDisp_x_hosei;
            if (str_pos_x < 502 - moji_size[2] * 12 / 16) str_pos_x = 502 - moji_size[2] * 12 / 16;
            spr_gp_disp(NAME_SPR, 263, 20, str_pos_x << 4, (test_y_hosei + 196) << 5, 0xfffff9, 2, 0x80a04040, 192, 192, 0);
        }
        if (mSuper == 4) {
            get_spr_gp_size(NAME_SPR, moji_size, 264, 0, -1);
            str_pos_x = 512 - mDisp_x_hosei;
            if (str_pos_x < 502 - moji_size[2] * 12 / 16) str_pos_x = 502 - moji_size[2] * 12 / 16;
            if (mSalvo_id & 0xf00) {
                spr_gp_disp(NAME_SPR, 264, 20, str_pos_x << 4, (test_y_hosei + 208) << 5, 0xfffff9, 2, 0x802080c0, 192, 192, 0);
            } else {
                spr_gp_disp(NAME_SPR, 264, 20, str_pos_x << 4, (test_y_hosei + 196) << 5, 0xfffff9, 2, 0x802080c0, 192, 192, 0);
            }
        }
        mDisp_x_hosei += 12;
        if (!(DAT_004ea170 & 0x8000) && mSalvo_disp_timer > 0) {
            mSalvo_disp_timer--;
        }
    } else {
        mSuper = 0;
    }
    if (mAppeal_disp_timer > 0) {
        entry_new_salvo_name(this, 7, 1);
    }
    if (mProduct_salvo_id != 0xffff && mProduct_salvo_id != 7 && mProduct_salvo_timer > 0) {
        if (!(unsigned char)entry_new_salvo_name(this, (unsigned char)mProduct_salvo_id, 0)) {
            mProduct_salvo_id = 0xffff;
        }
    }
    spr_gp_disp(NUM_SPR, 98, 20, 5168, 6784, 0xfffff9, 2, 0x807f7f7f, 256, 256, 0);
    number = mDisp_total_salvo;
    total_size = 0;
    if (number >= 1000000) number = 999999;
    for (i = 0; i < 6; i++) {
        disp_number = number % 10;
        disp_id = disp_number == 0 ? 45 : disp_number + 35;
        spr_gp_disp(NUM_SPR, disp_id, 20, (428 - total_size + posx_hosei[disp_number]) << 4, (salvo_num_posy_tbl[disp_number] + 211) << 5, 0xfffff9, 2, 0x807f7f7f, 304, 304, 0);
        total_size += (unsigned char)(salvo_num_posx_tbl[disp_number] - posx_hosei[disp_number]);
        if (!(number /= 10)) break;
    }
    spr_gp_disp(NUM_SPR, 25, 20, 7600, 6752, 0xfffff9, 2, 0x807f7f7f, 160, 160, 0);
    if (pPl->mId != 3 && pPl->mId != 10 && mMeter_max >= 100) {
        POLY_FT4_UV * pPg;
        short w0;
        int meter;

        pPg = (POLY_FT4_UV *)packet_malloc((classSYSTEM *)&DAT_004ea140, 144);
        if (pPg) {
            meter = mMeter;
            if (mMeter_max < meter) meter = mMeter_max;
            if (super_mode == 1) {
                attention_count++;
                if (attention_count < 30) {
                    spr_gp_disp(NAME_SPR, 259, 20, 2640, 5920, 0xfffff9, 3, 0x807f7f7f, 256, 256, 0);
                    spr_gp_disp(NUM_SPR, 19, 20, 3920, 6304, 0xfffff9, 3, 0x807f7f7f, 256, 256, 0);
                    spr_gp_disp((classANM_SPR *)&DAT_00500aac, 299, 20, 4064, 6304, 0xfffff9, 3, 0x807f7f7f, 256, 256, 0);
                    spr_gp_disp(NUM_SPR, 21, 20, 4432, 6304, 0xfffff9, 3, 0x807f7f7f, 256, 256, 0);
                } else if (attention_count > 60) {
                    attention_count = 0;
                }
            }
            spr_gp_disp(NUM_SPR, 9, 20, 6544, 5728, 0xfffff9, 2, 0x807f7f7f, 256, 256, 0);
            if (!DAT_004ff574) {
                w0 = meter * 136 / mMeter_max;
                w0 += (short)(((DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u) >> 9 & 7) - 3);
                if (w0 < 0) w0 = 0;
            } else {
                w0 = meter * 142 / mMeter_max;
            }
            meter = w0;
            pPg->Tag = 0x80000000;
            pPg->Attribute = 0x44380354;
            pPg->pTex_handle = get_tex_handle((classVRAM *)&DAT_004ecd50, 1, 18);
            pPg->Pix_no = 1;
            pPg->Clut_no = 0;
            pPg->Uv0 = 0x4800000;
            pPg->Uv1 = (meter << 4) | 0x4800000;
            pPg->Uv2 = 0x8000000;
            pPg->Uv3 = (meter << 4) | 0x8000000;
            pPg->Attribute |= 100 << 11;
            pPg->Fix = 127;
            pPg->Rgba = mMeter_rgba;
            pPg->Xy0 = 0x83a885c0;
            pPg->Z0 = 0xfffff9;
            pPg->Xy1 = ((((short)(meter + 348) + 1792) << 4) & 0xffff) | 0x83a80000;
            pPg->Z1 = 0xfffff9;
            pPg->Xy2 = 0x856885c0;
            pPg->Z2 = 0xfffff9;
            pPg->Xy3 = ((((short)(meter + 348) + 1792) << 4) & 0xffff) | 0x85680000;
            pPg->Z3 = 0xfffff9;
            entry((classPRIM_OT *)&DAT_004f0800, pPg, 2);
        }
        if (DAT_00560414 > 0) {
            POLY_F4 * pPg;
            short x1;

            pPg = (POLY_F4 *)packet_malloc((classSYSTEM *)&DAT_004ea140, 48);
            if (pPg) {
                x1 = DAT_0055fd00.chain_timer_get() * 100 / DAT_0055fd00.chain_timer_max_get() + 341;
                pPg->Tag = 0x80000000;
                pPg->Attribute = 0x34200244;
                pPg->Attribute |= 100 << 11;
                pPg->Fix = 128;
                pPg->Rgba = 0x7f7f0f0f;
                pPg->Xy0 = 0x85888550;
                pPg->Z0 = 0xfffff9;
                pPg->Xy1 = (((x1 + 1792) << 4) & 0xffff) | 0x85880000;
                pPg->Z1 = 0xfffff9;
                pPg->Xy2 = 0x85a88550;
                pPg->Z2 = 0xfffff9;
                pPg->Xy3 = (((x1 + 1792) << 4) & 0xffff) | 0x85a80000;
                pPg->Z3 = 0xfffff9;
                entry((classPRIM_OT *)&DAT_004f0800, pPg, 2);
            }
        }
    }
    {
        REG * pReg = (REG *)packet_malloc((classSYSTEM *)&DAT_004ea140, 4);
        pReg->Tag = 0x80000000;
        pReg->Attribute = 0x4100048;
        pReg->Reg = 0x5020b;
        entry((classPRIM_OT *)&DAT_004f0800, pReg, 2);
    }
    return 0;
}

#endif
