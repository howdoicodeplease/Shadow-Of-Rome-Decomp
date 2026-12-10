// Recovered from c_omake_task.cpp: trans_cheat at 0x3f9440, 1192 bytes.
// fable2 clean C

// Recovered from c_omake_task.cpp: trans_cheat at 0x3f9440, 1192 bytes.
// classOMAKE_TASK::trans_cheat: draws the cheat page of the extras menu: the
// cursor bar, one line per cheat with its on/off words (or the locked text),
// the help text of the cheat under the cursor and the button guide.

#ifndef RECOVERED_TRANS_CHEAT_CPP
#define RECOVERED_TRANS_CHEAT_CPP

class classANM_SPR;
class classMESSAGE;
class classPRIM_OT;
class classSYSTEM;

class classCONFIGDATA {
public:
    unsigned char _pad_0[4];
    unsigned char mLanguage;        // +0x04
    unsigned char _pad_5[10];
    unsigned char mMess_type;       // +0x0f
    unsigned char _pad_10[8];
    unsigned int mCheat_flag[2];    // +0x18
};

class TILE {
public:
    unsigned int Tag;
    unsigned int Attribute;
    unsigned char R0;
    unsigned char G0;
    unsigned char B0;
    unsigned char A0;
    unsigned char Fog_r;
    unsigned char Fog_g;
    unsigned char Fog_b;
    unsigned char Fix;
    unsigned short X0;
    unsigned short Y0;
    unsigned int Z0;
    unsigned short X1;
    unsigned short Y1;
    unsigned int Z1;
};

struct CHEAT_TBL {
    short mFlag_no;                 // +0x0
    short mName;                    // +0x2
    short mMess;                    // +0x4
    short mMess_lock;               // +0x6
};

class classOMAKE_TASK {
public:
    unsigned char _pad_0[0xfb8];
    classANM_SPR *mpSpr;            // +0xfb8
    unsigned char _pad_fbc;
    signed char mCursor;            // +0xfbd
    unsigned short mCheat_bit;      // +0xfbe
    void trans_cheat(void);
};

typedef int sceVu0IVECTOR[4] __attribute__((aligned(16)));

extern classCONFIGDATA Configdata;
extern CHEAT_TBL DAT_00494bb0[];
extern char System[];
extern char Prim_ot[];
extern char Message[];

extern "C" void *packet_malloc(classSYSTEM *, unsigned int);
extern "C" void entry(classPRIM_OT *, void *, unsigned int);
extern "C" short mess_print(classMESSAGE *, unsigned short, unsigned char, short, short, unsigned int, unsigned int, unsigned char);
extern "C" int spr_gp_disp(classANM_SPR *, unsigned int, unsigned int, int, int, int, int, unsigned int, int, int, unsigned short);
extern "C" int get_print_size(classMESSAGE *, int *, unsigned short, unsigned char, unsigned int);

#define MESS_FLAG (Configdata.mMess_type ? 3 : 0)
#define COL(a, b) (Configdata.mLanguage != 1 ? b : a)

// Set once the cheat has been unlocked in the save data.
static inline int cheat_open(unsigned int no)
{
    unsigned int *flag = Configdata.mCheat_flag;
    unsigned int *p = &flag[no >> 5];
    return *p & (1 << (no & 0x1f));
}

void classOMAKE_TASK::trans_cheat(void)
{
    sceVu0IVECTOR size;
    TILE *pTile;
    CHEAT_TBL *pTbl;
    short i;
    short y;
    short mess;
    unsigned int on_col;
    unsigned int off_col;

    pTile = (TILE *)packet_malloc((classSYSTEM *)System, 32);
    if (pTile) {
        y = mCursor * 28 + 108;
        pTile->Tag = 0x80000000;
        pTile->Attribute = 0x14180246;
        *(unsigned int *)&pTile->X0 = ((y + 3872) << 19) | 0x7640;
        pTile->Z0 = 0xfffff6;
        *(unsigned int *)&pTile->X1 = ((y + 3895) << 19) | 0x8a00;
        pTile->Z1 = 0xfffff6;
        pTile->Attribute |= 0x34000;
        pTile->Fix = 56;
        *(unsigned int *)&pTile->R0 = 0x2f404040;
        entry((classPRIM_OT *)Prim_ot, pTile, 3);
    }
    for (i = 0; i < 6; i++) {
        pTbl = &DAT_00494bb0[i];
        if (Configdata.mCheat_flag[(unsigned int)pTbl->mFlag_no >> 5] & (1 << (pTbl->mFlag_no & 0x1f))) {
            y = i * 28 + 110;
            mess_print((classMESSAGE *)Message, pTbl->mName, MESS_FLAG, 108, y, COL(119, 136) | 0xc00, 0xfffff7, 80);
            if (mCheat_bit & (1 << i)) {
                on_col = COL(119, 136) | 0x2000;
                off_col = COL(119, 136) | 0xc00;
            } else {
                on_col = COL(119, 136) | 0xc00;
                off_col = COL(119, 136) | 0x2000;
            }
            mess_print((classMESSAGE *)Message, 451, MESS_FLAG, 308, y, on_col, 0xfffff7, 80);
            mess_print((classMESSAGE *)Message, 450, MESS_FLAG, 368, y, off_col, 0xfffff7, 80);
        } else {
            y = i * 28 + 119;
            on_col = COL(119, 136) | 0x2000c00;
            mess_print((classMESSAGE *)Message, 600, MESS_FLAG, 256, y, on_col, 0xfffff7, 80);
        }
    }
    pTbl = &DAT_00494bb0[mCursor];
    if (cheat_open(pTbl->mFlag_no)) {
        mess = pTbl->mMess;
    } else {
        mess = pTbl->mMess_lock;
    }
    mess_print((classMESSAGE *)Message, mess, MESS_FLAG, 108, 295, COL(119, 136) | 0xc00, 0xfffff7, 80);
    get_print_size((classMESSAGE *)Message, size, 679, MESS_FLAG, 0xc88);
    y = 408 - size[2];
    mess_print((classMESSAGE *)Message, 679, MESS_FLAG, y, 365, 0xc88, 0xfffff7, 80);
    spr_gp_disp(mpSpr, 6, 76, 256, 256, 0xfffff5, 3, 0x80808080, 256, 256, 0);
}

#endif
