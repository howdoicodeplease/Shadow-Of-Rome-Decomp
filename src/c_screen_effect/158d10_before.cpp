// Recovered from c_screen_effect.cpp: before at 0x158d10, 584 bytes.
// clean C; SCE GS_SET_DISPLAY macro; second tag count as a byte difference /16 so CSE keeps it separate

// classSCREEN_EFFECT::before at 0x158d10 (c_screen_effect.cpp)
// Opens the frame's screen effect packet: sets the display position (user
// offset plus quake) for the video mode, then closes the DMA and GIF tags
// of the packet and hands it to the display list.

#ifndef RECOVERED_BEFORE_CPP
#define RECOVERED_BEFORE_CPP

typedef unsigned long u_long;
typedef unsigned int QWORD[4];

class classSYSTEM;

class classCONFIGDATA {
public:
    unsigned char mVersion;
    unsigned char mRegion;
    unsigned char mFreq_mode;
    unsigned char mAge_limit;
    unsigned char mLanguage;
    signed char mDisp_user_ofs_x;
    signed char mDisp_user_ofs_y;
};

class classSCREEN_EFFECT {
public:
    unsigned int m0;
    unsigned int mFlag;         // +0x4
    unsigned int m8;
    short mDisp_x;              // +0xc
    short mDisp_y;              // +0xe

    void quake(short *pDisp_x, short *pDisp_y);
    void before(void);
};

class classDISPLAY_LIST {
public:
    void entry(void *pTop, void *pEnd, unsigned int displv);
};

extern classCONFIGDATA Configdata;
extern char System[];
extern unsigned int DAT_004ea168;
extern classDISPLAY_LIST DAT_004ec4f0;
extern u_long DAT_004ec820;
extern u_long DAT_004ec858;
extern QWORD *DAT_004b1c00 __attribute__((section(".sdata")));

#define GS_SET_DISPLAY(dx, dy, magh, magv, dw, dh)     ((u_long)(dx) | ((u_long)(dy) << 12) | ((u_long)(magh) << 23) |     ((u_long)(magv) << 27) | ((u_long)(dw) << 32) | ((u_long)(dh) << 44))

extern "C" void *packet_malloc(classSYSTEM *, unsigned int);

void classSCREEN_EFFECT::before(void)
{
    QWORD *pPacket_data_top;
    QWORD *pPacket_gif_tag;
    unsigned int n;
    short disp_x;
    short disp_y;

    if (DAT_004ea168 & 0x20000000) return;
    if (DAT_004ea168 & 0x1000000) return;
    pPacket_data_top = (QWORD *)packet_malloc((classSYSTEM *)System, 0x10000);
    if (pPacket_data_top == 0) return;
    DAT_004b1c00 = pPacket_data_top;
    DAT_004b1c00 += 2;
    disp_x = mDisp_x + Configdata.mDisp_user_ofs_x;
    disp_y = mDisp_y + Configdata.mDisp_user_ofs_y;
    pPacket_gif_tag = pPacket_data_top + 1;
    if (mFlag & 0x100) quake(&disp_x, &disp_y);
    {
    int y = disp_y;
    int x = disp_x;
    if (Configdata.mFreq_mode == 2) {
        DAT_004ec858 = GS_SET_DISPLAY(x * 5 + 636, y + 72, 4, 0, 2559, 509);
        DAT_004ec820 = DAT_004ec858;
    } else {
        DAT_004ec858 = GS_SET_DISPLAY(x * 5 + 636, y + 50, 4, 0, 2559, 447);
        DAT_004ec820 = DAT_004ec858;
    }
    }
    {
    QWORD *pCur = DAT_004b1c00;
    if (pCur == pPacket_gif_tag + 1) return;
    if (pCur >= pPacket_data_top + 0x1000) return;
    n = pCur - pPacket_data_top - 1;
    *(u_long *)pPacket_data_top = (u_long)n | 0x10000000;
    (*pPacket_data_top)[2] = 0;
    (*pPacket_data_top)[3] = n | 0x50000000;
    n = ((char *)pCur - (char *)pPacket_data_top) / 16 - 2;
    *(u_long *)pPacket_gif_tag = (u_long)n | ((u_long)0x10000000 << 32 | 0x8000);
    ((u_long *)pPacket_gif_tag)[1] = 14;
    *(u_long *)pCur = 0x70000000;
    (*pCur)[2] = 0;
    (*pCur)[3] = 0;
    DAT_004ec4f0.entry(pPacket_data_top, pCur, 1);
    }
}

#endif
