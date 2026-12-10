// Recovered from em30.cpp: Em30_init at 0x397250, 264 bytes.
// Em30 init: installs handlers 0x397200/0x3937f0/0x393840/0x393d80/0x393150/0x392fe0, clears m710 bit 19, sets the work pointer to pEm+0x9a0 with m0a=1 and m18=set_no_work_get(2,0), then m50|=0x8000, m730|=1, m710|=0x88, m448|=0x77000000000, m67c=1, m75e=-1 twice and Hp_bar_init(1).

#ifndef RECOVERED_EM30_INIT_CPP
#define RECOVERED_EM30_INIT_CPP

class classEMNPC_CORE;
struct EM_WORK {
    char pad0[0xa];
    unsigned char m0a;
    char pad1[0x18 - 0xb];
    unsigned int m18;
};
extern char S_397200[], S_3937f0[], S_393840[], S_393d80[], S_393150[], S_392fe0[];
extern EM_WORK *DAT_004b1f14 __attribute__((section(".sdata")));
extern char DAT_004e69e0 __attribute__((section(".data")));
extern "C" void func_2565b0(void *);
extern "C" void func_256490(void *);
extern "C" void *set_no_work_get(void *, int, unsigned int);
extern "C" void Hp_bar_init(unsigned char);

void Em30_init(classEMNPC_CORE *pEm)
{
    unsigned char *p = (unsigned char *)pEm;
    func_2565b0(pEm);
    *(unsigned int *)(p + 0x698) = (unsigned int)S_397200;
    *(unsigned int *)(p + 0x69c) = (unsigned int)S_3937f0;
    *(unsigned int *)(p + 0x6c8) = (unsigned int)S_393840;
    *(unsigned int *)(p + 0x6c4) = (unsigned int)S_393d80;
    *(unsigned int *)(p + 0x6a0) = (unsigned int)S_393150;
    *(unsigned int *)(p + 0x6b8) = (unsigned int)S_392fe0;
    *(unsigned int *)(p + 0x710) &= 0xfff7ffff;
    func_256490(pEm);
    DAT_004b1f14 = (EM_WORK *)(p + 0x9a0);
    DAT_004b1f14->m0a = 1;
    DAT_004b1f14->m18 = (unsigned int)set_no_work_get(&DAT_004e69e0, 2, 0);
    *(unsigned int *)(p + 0x50) |= 0x8000;
    *(signed char *)(p + 0x730) |= 1;
    *(unsigned int *)(p + 0x710) |= 0x88;
    *(unsigned long long *)(p + 0x448) |= 0x77000000000ULL;
    *(unsigned char *)(p + 0x67c) = 1;
    *(signed char *)(p + 0x75e) = -1;
    *(volatile signed char *)(p + 0x75e) = -1;
    Hp_bar_init(1);
}

#endif
