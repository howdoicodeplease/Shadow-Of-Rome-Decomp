// Recovered from c_effect.cpp: move_ready at 0x18fc60, 124 bytes.
// EE quadword copy through include/vu0.h

#ifndef RECOVERED_MOVE_READY_CPP
#define RECOVERED_MOVE_READY_CPP

#include "include/vu0.h"
extern "C" float _data_5231e0[4];
extern "C" float _data_5231f0[4];
class classEFC_SYS_COMMON { public: void move_ready_common(); };
class classEFC_SYS : public classEFC_SYS_COMMON {
public:
    char pad[20]; unsigned char shift; char pad2[3]; unsigned int flag; char pad3[64-28];
    sceVu0FVECTOR vec0; sceVu0FVECTOR vec1;
    void move_ready();
};
void classEFC_SYS::move_ready()
{
    move_ready_common();
    flag &= ~15;
    sceVu0CopyVector(vec0, _data_5231e0);
    sceVu0CopyVector(vec1, _data_5231f0);
    unsigned char level = *(unsigned char*)0x4e4830;
    shift = 4 >> (unsigned char)level;
}

#endif
