// Recovered from c_water.cpp: param_set_default at 0x306670, 408 bytes.
// big10 clean C

// Recovered from c_water.cpp: classWATER_SURFACE::param_set_default at 0x306670.
// Resets the draw parameters of water path `path` to the defaults of its
// type (types 2, 5 and 6 also scale z) and sets its flattening matrix.

#ifndef RECOVERED_PARAM_SET_DEFAULT_CPP
#define RECOVERED_PARAM_SET_DEFAULT_CPP

struct WATER_PARAM {
    unsigned char mType;            // +0x00
    unsigned char _pad_1[3];
    float mScale_x;                 // +0x04
    float mScale_y;                 // +0x08
    float mScale_z;                 // +0x0c
    unsigned long mAlpha;           // +0x10
    unsigned int mColor0;           // +0x18
    unsigned char _pad_1c[4];
    unsigned int mColor1;           // +0x20
    unsigned char _pad_24[0x1c];
    float mMatrix[4][4];            // +0x40
};

class classWATER_SURFACE {
public:
    unsigned char _pad_0[0x30];
    WATER_PARAM mParam[1];          // +0x30
    void param_set_default(unsigned int path);
};

void classWATER_SURFACE::param_set_default(unsigned int path)
{
    WATER_PARAM *pParam;
    float (*matrix)[4];

    pParam = &mParam[path];
    switch (pParam->mType) {
    case 1:
        pParam->mScale_x = 1.0f;
        pParam->mScale_y = 1.0f;
        pParam->mAlpha = 68;
        pParam->mColor0 = 0xfffefeff;
        pParam->mColor1 = 0x80606060;
        break;
    case 2:
        pParam->mScale_x = 1.0f;
        pParam->mScale_y = 1.0f;
        pParam->mScale_z = 1.0f;
        pParam->mAlpha = 68;
        pParam->mColor0 = 0xfffefeff;
        pParam->mColor1 = 0x80606060;
        break;
    case 3:
        pParam->mScale_x = 1.0f;
        pParam->mScale_y = 1.0f;
        pParam->mAlpha = 68;
        pParam->mColor0 = 0xfffefeff;
        pParam->mColor1 = 0x80606060;
        break;
    case 5:
    case 6:
        pParam->mScale_x = 1.0f;
        pParam->mScale_y = 1.0f;
        pParam->mScale_z = 1.0f;
        pParam->mAlpha = 68;
        pParam->mColor0 = 0xfffefeff;
        pParam->mColor1 = 0x80606060;
        break;
    default:
        pParam->mScale_x = 1.0f;
        pParam->mScale_y = 1.0f;
        pParam->mAlpha = 68;
        pParam->mColor0 = 0xfffefeff;
        pParam->mColor1 = 0x80606060;
        break;
    }
    matrix = pParam->mMatrix;
    matrix[0][0] = 1.0f;
    matrix[0][1] = 0.0f;
    matrix[0][2] = 0.0f;
    matrix[0][3] = 0.0f;
    matrix[1][0] = 0.0f;
    matrix[1][1] = 0.0f;
    matrix[1][2] = 0.0f;
    matrix[1][3] = 0.0f;
    matrix[2][0] = 0.0f;
    matrix[2][1] = 1.0f;
    matrix[2][2] = 0.0f;
    matrix[2][3] = 0.0f;
    matrix[3][0] = 0.0f;
    matrix[3][1] = 0.0f;
    matrix[3][2] = 1.0f;
    matrix[3][3] = 0.0f;
}

#endif
