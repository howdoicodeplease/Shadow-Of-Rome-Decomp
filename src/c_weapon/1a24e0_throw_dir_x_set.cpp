// Recovered from c_weapon.cpp: classWEAPON::throw_dir_x_set at
// Clean C (no inline asm outside vu0.h).

// Recovered from c_weapon.cpp: classWEAPON::throw_dir_x_set at
// 0x1a24e0, 200 bytes. Frontier function: generated from a Ghidra draft,
// then repaired. The matrix words need the explicit array; the 0xd0 loads
// are forced with asm so the compiler does not hoist one base pointer.

#ifndef RECOVERED_THROW_DIR_X_SET_CPP
#define RECOVERED_THROW_DIR_X_SET_CPP

extern "C" int retail_Dir_get__Fffff(float, float, float, float);
extern "C" float retail_Vu0_vector_length__FPf(void*);
extern "C" void retail_Om_make_virtual_matrix_ZYX__FP7_JNT_WKPf(void*, void*);
extern "C" void retail_Om_make_virtual_matrix_XYZ__FP7_JNT_WKPf(void*, void*);

struct WEAPON_JNT_VIEW {
    char pad[0xd0];
    void * volatile mpJnt;    // +0xd0, reloaded in each branch
};

class classWEAPON {
public:
    void throw_dir_x_set();
};

void classWEAPON::throw_dir_x_set()
{
    float afStack_30 [4];
    unsigned int uStack_20;
    unsigned int uStack_1c;
    unsigned int uStack_18;
    unsigned int uStack_14;
    unsigned int* self = (unsigned int*)this;
    
    afStack_30[0] = *(float *)(((char*)self + 0x90)) - *(float *)(((char*)self + 0xa0));
    afStack_30[1] = 0.0;
    afStack_30[2] = *(float *)(((char*)self + 0x98)) - *(float *)(((char*)self + 0xa8));
    
    float fVar1 = retail_Vu0_vector_length__FPf((void*)(afStack_30));
    int iVar2 = retail_Dir_get__Fffff(0.0, *(float *)(((char*)self + 0xa4)), fVar1, *(float *)(((char*)self + 0x94)));
    
    short dVar3 = (short)iVar2;
    unsigned short sVar3 = (dVar3 - 0x400) & 0xfff;
    *(unsigned short *)(*(int *)(((char*)self + 0xd0)) + 0xc0) = sVar3;
    
    unsigned int mat[4];
    mat[0] = 0;
    mat[1] = 0;
    mat[2] = 0;
    mat[3] = 0x3f800000;
    
    unsigned long long uVar4 = *(unsigned long long *)(((char*)self + 0x4f0)) & 0x7000;
    if (uVar4 == 0x3000) {
        void *w = ((WEAPON_JNT_VIEW *)self)->mpJnt;
        retail_Om_make_virtual_matrix_XYZ__FP7_JNT_WKPf((void*)(w), (void*)(mat));
    }
    else {
        void *w = ((WEAPON_JNT_VIEW *)self)->mpJnt;
        retail_Om_make_virtual_matrix_ZYX__FP7_JNT_WKPf((void*)(w), (void*)(mat));
    }
    return;
}

#endif
