#ifndef RECOVERED_C_CTRL03_MOVE_INIT_CPP
#define RECOVERED_C_CTRL03_MOVE_INIT_CPP

// Recovered from ctrl03.cpp: ctrl03_move_init at 0x2ef9d0, 144 bytes.
// Builds two float[4] offset arrays from the CTRL03_FREE size at +0xc/+0x10/
// +0x14 (ofs0 negates x and z, ofs1 keeps them), then calls add_cube_model on
// Adj_scr_man (0x4c8a60) with no parent, the free-slot handle at offset 0,
// the control position at +0x90, the +0xb2 short, both offset arrays, the
// +0x18 byte and a zero no-adj flag.  Finally it sets the repeat numbers to
// (1, 0, 0).
//
// The 9th argument lands on the stack as `sd zero,0(sp)`.

struct CTRL03_FREE {
    char handle[0xc];
    float size_x;
    float size_y;
    float size_z;
};

class classCTRL {
public:
    char pad0[0x15];
    unsigned char mRno1;
    unsigned char mRno2;
    unsigned char mRno3;
    unsigned char mFree0;
    char pad1[0x90 - 0x19];
    char mPos[0xb2 - 0x90];
    short mB2;
    char pad2[0x3a4 - 0xb4];
    CTRL03_FREE *mpFree;
};

extern unsigned char DAT_004c8a60[];

extern "C" unsigned int add_cube_model(
    void *, void *, void *, float *, int, float *, float *, int, int);

void ctrl03_move_init(classCTRL *pCtrl)
{
    CTRL03_FREE *pFree = pCtrl->mpFree;
    float ofs0[4];
    float ofs1[4];

    ofs0[0] = -pFree->size_x;
    ofs1[0] = pFree->size_x;
    ofs0[1] = 0.0f;
    ofs1[1] = pFree->size_y;
    ofs0[2] = -pFree->size_z;
    ofs1[2] = pFree->size_z;
    add_cube_model(DAT_004c8a60, 0, &pFree->handle,
                   (float *)((char *)pCtrl + 0x90), pCtrl->mB2,
                   ofs0, ofs1, pCtrl->mFree0, 0);
    pCtrl->mRno1 = 1;
    pCtrl->mRno2 = 0;
    pCtrl->mRno3 = 0;
}

#endif
