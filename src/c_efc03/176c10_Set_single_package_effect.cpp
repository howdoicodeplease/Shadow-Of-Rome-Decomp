// Recovered from c_efc03.cpp: Set_single_package_effect at 0x176c10, 624 bytes.
// small clean C

// Set_single_package_effect  0x176c10  (624 bytes)
// Starts one effect from a packaged effect set entry: picks the event (+32)
// or area (+16) variant from Attr bits 2 and 1, asks the effect system for
// an effect of that type, then runs the matching init for the entry type
// (stand, generator, polygon, polyline or particle). An unknown type marks
// the new effect for deletion. Returns the effect, or 0.

#ifndef RECOVERED_SET_SINGLE_PACKAGE_EFFECT_CPP
#define RECOVERED_SET_SINGLE_PACKAGE_EFFECT_CPP

struct EFC_SET_DATA {
    unsigned char mNo;                  // +0x0
    unsigned char mGroup;               // +0x1
    unsigned char mType;                // +0x2
};

struct EFC_SET_DATA_STAND;
struct EFC_SET_DATA_GENERATOR;
struct EFC_SET_DATA_POLYGON;
struct EFC_SET_DATA_PARTICLE;

class classEFFECT {
public:
    unsigned char _pad_0[0x10];
    unsigned short mFlag;               // +0x10
};

class classEFC_SYS_COMMON {
public:
    classEFFECT *call(unsigned long id);
};

class classEFC_SET_STAND {
public:
    void efc_set_stand_init_event(EFC_SET_DATA_STAND *);
    void efc_set_stand_init_area(EFC_SET_DATA_STAND *);
    void efc_set_stand_init(EFC_SET_DATA_STAND *);
    void efc_set_polyline_init_event(EFC_SET_DATA_STAND *);
    void efc_set_polyline_init_area(EFC_SET_DATA_STAND *);
    void efc_set_polyline_init(EFC_SET_DATA_STAND *);
};

class classEFC_SET_GENERATOR_MAIN {
public:
    void efc_set_generator_main_init(EFC_SET_DATA_GENERATOR *);
};

class classEFC_SET_POLYGON {
public:
    void efc_set_polygon_init_event(EFC_SET_DATA_POLYGON *);
    void efc_set_polygon_init_area(EFC_SET_DATA_POLYGON *);
    void efc_set_polygon_init(EFC_SET_DATA_POLYGON *);
};

class classEFC_SET_PARTICLE {
public:
    void efc_set_particle_init(EFC_SET_DATA_PARTICLE *);
};

extern classEFC_SYS_COMMON DAT_004e7490;

classEFFECT *Set_single_package_effect(EFC_SET_DATA *pData, unsigned int Attr)
{
    classEFFECT *pEfc;
    unsigned char tofs;

    if (pData->mType > 12)
        return 0;
    if (Attr & 2)
        tofs = 32;
    else if (Attr & 1)
        tofs = 16;
    else
        tofs = 0;
    if ((pEfc = DAT_004e7490.call((((unsigned long)Attr & 0xffffffff) << 32) |
                                  ((unsigned long)pData->mNo | ((unsigned long)pData->mGroup << 8) | 0x30000 |
                                   (((unsigned long)(pData->mType + tofs) & 0xff) << 24)))) == 0)
        return 0;
    switch (pData->mType) {
    case 0:
        if (tofs == 32)
            ((classEFC_SET_STAND *)pEfc)->efc_set_stand_init_event((EFC_SET_DATA_STAND *)pData);
        else if (tofs == 16)
            ((classEFC_SET_STAND *)pEfc)->efc_set_stand_init_area((EFC_SET_DATA_STAND *)pData);
        else
            ((classEFC_SET_STAND *)pEfc)->efc_set_stand_init((EFC_SET_DATA_STAND *)pData);
        break;
    case 1:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        ((classEFC_SET_GENERATOR_MAIN *)pEfc)->efc_set_generator_main_init((EFC_SET_DATA_GENERATOR *)pData);
        break;
    case 2:
        if (tofs == 32)
            ((classEFC_SET_POLYGON *)pEfc)->efc_set_polygon_init_event((EFC_SET_DATA_POLYGON *)pData);
        else if (tofs == 16)
            ((classEFC_SET_POLYGON *)pEfc)->efc_set_polygon_init_area((EFC_SET_DATA_POLYGON *)pData);
        else
            ((classEFC_SET_POLYGON *)pEfc)->efc_set_polygon_init((EFC_SET_DATA_POLYGON *)pData);
        break;
    case 3:
        if (tofs == 32)
            ((classEFC_SET_STAND *)pEfc)->efc_set_polyline_init_event((EFC_SET_DATA_STAND *)pData);
        else if (tofs == 16)
            ((classEFC_SET_STAND *)pEfc)->efc_set_polyline_init_area((EFC_SET_DATA_STAND *)pData);
        else
            ((classEFC_SET_STAND *)pEfc)->efc_set_polyline_init((EFC_SET_DATA_STAND *)pData);
        break;
    case 4:
        ((classEFC_SET_PARTICLE *)pEfc)->efc_set_particle_init((EFC_SET_DATA_PARTICLE *)pData);
        break;
    default:
        pEfc->mFlag |= 0x8000;
        return 0;
    }
    return pEfc;
}

#endif
