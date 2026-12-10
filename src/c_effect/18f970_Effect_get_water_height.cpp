// Recovered from c_effect.cpp: Effect_get_water_height at 0x18f970, 404 bytes.
// Effect_get_water_height

#ifndef RECOVERED_EFFECT_GET_WATER_HEIGHT_CPP
#define RECOVERED_EFFECT_GET_WATER_HEIGHT_CPP

enum SCREFC_ID { SCREFC_ID_DUMMY = 0x7fffffff };

class SCREFC_HDR {
public:
    char pad0[3];
    unsigned char m3;
};

class SCREFC_WATER {
public:
    char pad0[3];
    unsigned char m3;
    char pad4[0x28 - 4];
    float mHeight;
    char pad2c[0x6c - 0x2c];
    int m6c;
};

class classSCREFC {
public:
    SCREFC_HDR *get_effect(SCREFC_ID, SCREFC_HDR *);
};

class classWATER_SURFACE {
public:
    char pad0[0x14];
    float mHeight;
};

class classWATER {
public:
    classWATER_SURFACE *get_water(classWATER_SURFACE *);
};

class classWATER_CTRL {
public:
    classWATER_SURFACE *get_water(float *);
};

extern classSCREFC DAT_00547280;
extern classWATER DAT_005558a0;
extern classWATER_CTRL DAT_0055f7d0;
extern unsigned short DAT_004be2e8;

int Effect_get_water_height(float *pos, float *height)
{
    int ret;
    SCREFC_WATER *pw;
    classWATER_SURFACE *pws;

    ret = -1;
    pw = (SCREFC_WATER *)DAT_00547280.get_effect((SCREFC_ID)18, 0);
    switch (DAT_004be2e8) {
    case 197:
        *height = -500.0f;
        ret = 1;
        break;
    case 199:
        *height = -490.0f;
        ret = 1;
        break;
    case 207:
        *height = 90.0f;
        ret = 1;
        break;
    case 194:
        *height = -60.0f;
        ret = 1;
        break;
    case 147:
        ret = 1;
        *height = -965.9f;
        break;
    default:
        if (pw) {
            ret = 0;
            if (pw->m6c && pw->m3) {
                ret = 1;
                *height = pw->mHeight;
            }
        }
        if (DAT_005558a0.get_water(0)) {
            if (ret == -1)
                ret = 0;
            if ((pws = DAT_0055f7d0.get_water(pos)) != 0) {
                if (ret) {
                    if (!(pws->mHeight <= *height))
                        *height = pws->mHeight;
                } else {
                    ret = 1;
                    *height = pws->mHeight;
                }
            }
        }
        break;
    }
    return ret;
}

#endif
