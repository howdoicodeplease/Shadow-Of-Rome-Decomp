// Recovered from em49.cpp: Em49_init at 0x3cbf10, 224 bytes.
// Em49 init: installs the six callbacks at 0x3cbde0/0x3cbdd0/0x3cbdc0/0x3cbd70/0x3cb8f0/0x3cb8e0, stores the 0x3cb750/0x3cb790 handlers, a24=5, m710|=0x10, m714|=8, runs func_256490 and writes 300.0 into the m43c node when func_173660 returns one.

#ifndef RECOVERED_EM49_INIT_CPP
#define RECOVERED_EM49_INIT_CPP

class classEMNPC_CORE;
extern char S_3cbde0[], S_3cbdd0[], S_3cbdc0[], S_3cbd70[], S_3cb8f0[], S_3cb8e0[], S_3cb750[], S_3cb790[];
extern "C" void func_2565b0(void *);
extern "C" void func_24fac0(void *, void *);
extern "C" void func_24fab0(void *, void *);
extern "C" void func_24fa70(void *, void *);
extern "C" void func_24faa0(void *, void *);
extern "C" void func_24fa90(void *, void *);
extern "C" void func_2318a0(void *, void *);
extern "C" void func_256490(void *);
extern "C" void *func_173660(void *, int);

void Em49_init(classEMNPC_CORE *pEm)
{
    unsigned char *p = (unsigned char *)pEm;
    func_2565b0(pEm);
    func_24fac0(pEm, (void *)S_3cbde0);
    func_24fab0(pEm, (void *)S_3cbdd0);
    func_24fa70(pEm, (void *)S_3cbdc0);
    func_24faa0(pEm, (void *)S_3cbd70);
    func_24fa90(pEm, (void *)S_3cb8f0);
    func_2318a0((void *)*(unsigned int *)(p + 0xa00), (void *)S_3cb8e0);
    *(unsigned int *)(p + 0x69c) = (unsigned int)S_3cb750;
    *(unsigned int *)(p + 0x6c8) = (unsigned int)S_3cb790;
    *(unsigned int *)(p + 0xa24) = 5;
    *(unsigned int *)(p + 0x710) |= 0x10;
    *(unsigned int *)(p + 0x714) |= 8;
    func_256490(pEm);
    {
        unsigned char *r = (unsigned char *)func_173660(p + 0x43c, 0);
        if (r != 0)
            *(float *)(r + 0x30) = 300.0f;
    }
}

#endif
