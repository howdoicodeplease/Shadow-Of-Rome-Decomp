#include "include/recovered_types.h"

class MD_PARTS_ENV_BACK { public: unsigned long I64[8]; };

void set_parts_env_back(QWORD* pTag, MD_PARTS_ENV_BACK* pPenv)
{
    unsigned long* q = (unsigned long*)pTag;
    unsigned long* e = (unsigned long*)pPenv;
    q[0] = (((unsigned long)pPenv) & 0xfffffff) << 32 | 0x30000004;
    *(unsigned int*)((char*)q + 8) = 0;
    *(unsigned int*)((char*)q + 0xc) = 0x50000004;
    q[2] = 0x70000000;
    *(unsigned int*)((char*)q + 0x18) = 0x11000000;
    *(unsigned int*)((char*)q + 0x1c) = 0;
    e[0] = 0x1000000000008003UL;
    e[1] = 0xe;
    e[2] = 0x517fd;
    e[3] = 0x47;
    e[4] = 5;
    e[5] = 1;
    e[6] = 0x360;
    e[7] = 0x14;
}
