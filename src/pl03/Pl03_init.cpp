#include "include/recovered_types.h"

extern unsigned char g_addr_4be348[];
extern unsigned char g_addr_4be34a[];
extern unsigned char g_addr_4be34c[];
extern unsigned char g_addr_4be34e[];

// Recovered from pl03.cpp: Pl03_init at 0x2aff00, 196 bytes.
// The four per-pad stat tables are named as linker symbols so the compiler
// materialises them with lui/addiu the way retail does.

void Pl03_init(classPLAYER* pPl)
{
    pPl->mLife_max = *(short*)(g_addr_4be34a + pPl->mPad_no * 136);
    pPl->mLife = *(short*)(g_addr_4be348 + pPl->mPad_no * 136);
    pPl->mVital_max = *(short*)(g_addr_4be34e + pPl->mPad_no * 136);
    pPl->mVital = *(short*)(g_addr_4be34c + pPl->mPad_no * 136);
    pPl->mHeight = 185.0f;
    pPl->mWeight = 80;
    pPl->mStun_point_max = 1000;
    pPl->mStun_point_dec = -1;
    pPl->mVital_dec = 0;
    pPl->mAttribute = 4097;
    pPl->mObj_adj_flag = -1;
}
