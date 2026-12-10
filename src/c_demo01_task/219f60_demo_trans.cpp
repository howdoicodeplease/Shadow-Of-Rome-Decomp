#ifndef RECOVERED_C_DEMO01_TASK_DEMO_TRANS_CPP
#define RECOVERED_C_DEMO01_TASK_DEMO_TRANS_CPP

// Recovered from c_demo01_task.cpp: classDEMO01_TASK::demo_trans at 0x219f60,
// 168 bytes.  Allocates a 0xc0 SPRT_UV from the SYSTEM at 0x4ea140, fills the
// tag/attribute/sprite fields (the R/G/B/A byte quad, the U/V and X/Y short
// pairs and the W/H pair are written as 32-bit words) and submits it through
// classPRIM_OT::entry at 0x4f07f0 with depth 5.

class classSYSTEM;
class classPRIM_OT;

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

class classDEMO01_TASK {
public:
    char pad0[0x8];
    unsigned char mPix_no;
    char pad1[0x10 - 0x9];
    void *mpTex;

    void demo_trans();
};

extern classSYSTEM DAT_004fa140;
extern classPRIM_OT DAT_004f07f0;

extern "C" SPRT_UV *packet_malloc(void *, unsigned int);
extern "C" void entry(void *, void *, unsigned int);

void classDEMO01_TASK::demo_trans()
{
    SPRT_UV *pPrim;

    pPrim = packet_malloc(&DAT_004fa140, 0xc0);
    if (pPrim == 0)
        return;
    pPrim->Tag = 0x80000000;
    pPrim->Attribute = 0x20280116;
    pPrim->pTex_handle = mpTex;
    pPrim->Pix_no = mPix_no;
    pPrim->Clut_no = 0;
    *(unsigned int *)&pPrim->R0 = 0x80808080;
    *(unsigned int *)&pPrim->X0 = 0x79007000;
    pPrim->Z0 = 0x00fffffa;
    *(unsigned int *)&pPrim->W = 0x1c002000;
    *(unsigned int *)&pPrim->U0 = 0;
    *(unsigned int *)&pPrim->U1 = 0x1c002000;
    entry(&DAT_004f07f0, pPrim, 5);
}

#endif
