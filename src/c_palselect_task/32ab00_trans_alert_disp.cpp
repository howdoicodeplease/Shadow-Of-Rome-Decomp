// Recovered from c_palselect_task.cpp: trans_alert_disp at 0x32ab00, 452 bytes.
// classPALSELECT_TASK::trans_alert_disp: alert sprite and message

#ifndef RECOVERED_TRANS_ALERT_DISP_CPP
#define RECOVERED_TRANS_ALERT_DISP_CPP

class classTEX_HANDLE;

struct SPRT_UV {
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
    void *pTex_handle;
    unsigned short Pix_no;
    unsigned short Clut_no;
    unsigned short U0;
    unsigned short V0;
    unsigned short U1;
    unsigned short V1;
    unsigned short X0;
    unsigned short Y0;
    unsigned int Z0;
    unsigned short W;
    unsigned short H;
    unsigned int reserved;
};

class classVRAM {
public:
    classTEX_HANDLE *get_tex_handle(unsigned char, unsigned int);
};

class classPRIM_OT {
public:
    void entry(void *, unsigned int);
};

class classMESSAGE {
public:
    short mess_print(unsigned short, unsigned char, short, short, unsigned int, unsigned int, unsigned char);
};

class classPALSELECT_TASK {
public:
    void trans_alert_disp(void);
};

extern SPRT_UV *DAT_004ecd3c;
extern classVRAM DAT_004ecd50;
extern classPRIM_OT DAT_004f07f0;
extern classMESSAGE DAT_004f0830;
extern unsigned short DAT_0046eaa0[6];
extern unsigned char DAT_0046ea50[];
extern unsigned char DAT_004b1508[] __attribute__((section(".sdata")));
extern unsigned char DAT_0055140f;
extern unsigned char DAT_00551404;

static inline int lang_sub()
{
    int l = DAT_00551404;
    if (l == 2)
        return 1;
    return l;
}

static inline unsigned char get_lang()
{
    int lang;
    if (DAT_0055140f == 0) {
        lang = lang_sub();
    } else {
        lang = 2;
    }
    return lang;
}

void classPALSELECT_TASK::trans_alert_disp(void)
{
    classTEX_HANDLE *phTitle_tex;
    SPRT_UV *pPrim;
    unsigned short prim_u;
    unsigned short *pData;
    unsigned char language;
    unsigned short prim_x;
    unsigned short prim_y;
    unsigned short prim_v;
    unsigned short prim_w;
    unsigned short prim_h;

    pData = DAT_0046eaa0;
    if (DAT_0055140f) {
        language = 2;
    } else {
        language = get_lang();
    }
    pPrim = DAT_004ecd3c++;
    phTitle_tex = DAT_004ecd50.get_tex_handle(3, 5648);
    prim_x = *pData++;
    prim_y = *pData++;
    prim_u = *pData++;
    prim_v = *pData++;
    prim_w = *pData++ - prim_u;
    prim_h = *pData++ - prim_v;
    pPrim->Tag = 0x80000000;
    pPrim->Attribute = 0x20280316;
    pPrim->pTex_handle = phTitle_tex;
    pPrim->Pix_no = 0;
    pPrim->Clut_no = 0;
    *(unsigned int *)&pPrim->R0 = 0x80808080;
    *(unsigned int *)&pPrim->X0 = (((prim_x + 0x700) << 4) & 0xffff) | ((prim_y + 0xf20) << 19);
    pPrim->Z0 = 0xfffffa;
    *(unsigned int *)&pPrim->W = (prim_w << 4) | (prim_h << 20);
    *(unsigned int *)&pPrim->U0 = (prim_u << 4) | (prim_v << 20);
    *(unsigned int *)&pPrim->U1 = ((prim_u + prim_w) << 4) | ((prim_v + prim_h) << 20);
    DAT_004f07f0.entry(pPrim, 5);
    DAT_004f0830.mess_print(DAT_004b1508[DAT_0046ea50[language]], 7, 256, 224, 0x2002077, 0xfffffc, 64);
}

#endif
