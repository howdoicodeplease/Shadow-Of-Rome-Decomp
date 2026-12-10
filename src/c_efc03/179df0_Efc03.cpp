// Recovered from c_efc03.cpp: Efc03 at 0x179df0, 728 bytes.
// small clean C

// Efc03 at 0x179df0, 728 bytes.

#ifndef RECOVERED_EFC03_CPP
#define RECOVERED_EFC03_CPP

#include "include/vu0.h"

class classEFFECT {
public:
    unsigned char _pad_0[3];
    unsigned char mProg_type; // +0x3
    unsigned char _pad_4[12];
    unsigned short mStatus; // +0x10
    unsigned char _pad_12[18];
    short mRadius; // +0x24
    short mAngle; // +0x26
    unsigned char _pad_28[118];
    short m9e; // +0x9e
    unsigned char _pad_a0[12];
    short mac; // +0xac
};

class classEFC_SET_GENERATOR_MAIN : public classEFFECT {
public:
    unsigned int efc_set_generator_main_move();
    unsigned int efc_set_generator_main_move_area();
    unsigned int efc_set_generator_main_move_event();
    unsigned int efc_set_pckt_gen_move();
    unsigned int efc_set_pckt_gen_move_area();
    unsigned int efc_set_pckt_gen_move_event();
};

class classEFC_SET_GENERATOR_SUB : public classEFFECT {
public:
    unsigned int efc_set_generator_sub_move_common();
    void efc_set_kfrm_gen_sub_move();
    void efc_set_path_gen_sub_move();
};

class classEFC_SET_PARTICLE : public classEFFECT {
public:
    void efc_set_particle_move();
    void efc_set_particle_move_area();
    void efc_set_particle_move_event();
};

class classEFC_SET_POLYGON : public classEFFECT {
public:
    void efc_set_polygon_move();
    void efc_set_polygon_move_area();
    void efc_set_polygon_move_event();
};

class classEFC_SET_STAND : public classEFFECT {
public:
    void efc_set_polyline_move();
    void efc_set_polyline_move_area();
    void efc_set_polyline_move_event();
    void efc_set_stand_move();
    void efc_set_stand_move_area();
    void efc_set_stand_move_event();
};

void Efc03(classEFFECT *pEfc)
{
    switch (pEfc->mProg_type) {
    case 0:
        ((classEFC_SET_STAND *)pEfc)->efc_set_stand_move();
        break;
    case 1:
        ((classEFC_SET_GENERATOR_MAIN *)pEfc)->efc_set_generator_main_move();
        break;
    case 2:
        ((classEFC_SET_POLYGON *)pEfc)->efc_set_polygon_move();
        break;
    case 3:
        ((classEFC_SET_STAND *)pEfc)->efc_set_polyline_move();
        break;
    case 4:
        ((classEFC_SET_PARTICLE *)pEfc)->efc_set_particle_move();
        break;
    case 5:
        ((classEFC_SET_GENERATOR_MAIN *)pEfc)->efc_set_pckt_gen_move();
        break;
    case 6:
        ((classEFC_SET_GENERATOR_MAIN *)pEfc)->efc_set_pckt_gen_move();
        break;
    case 7:
        ((classEFC_SET_GENERATOR_MAIN *)pEfc)->efc_set_generator_main_move();
        break;
    case 8:
        ((classEFC_SET_GENERATOR_MAIN *)pEfc)->efc_set_generator_main_move();
        break;
    case 9:
        ((classEFC_SET_GENERATOR_MAIN *)pEfc)->efc_set_pckt_gen_move();
        break;
    case 10:
        ((classEFC_SET_GENERATOR_MAIN *)pEfc)->efc_set_pckt_gen_move();
        break;
    case 16:
        ((classEFC_SET_STAND *)pEfc)->efc_set_stand_move_area();
        break;
    case 17:
        ((classEFC_SET_GENERATOR_MAIN *)pEfc)->efc_set_generator_main_move_area();
        break;
    case 18:
        ((classEFC_SET_POLYGON *)pEfc)->efc_set_polygon_move_area();
        break;
    case 19:
        ((classEFC_SET_STAND *)pEfc)->efc_set_polyline_move_area();
        break;
    case 20:
        ((classEFC_SET_PARTICLE *)pEfc)->efc_set_particle_move_area();
        break;
    case 21:
        ((classEFC_SET_GENERATOR_MAIN *)pEfc)->efc_set_pckt_gen_move_area();
        break;
    case 22:
        ((classEFC_SET_GENERATOR_MAIN *)pEfc)->efc_set_pckt_gen_move_area();
        break;
    case 23:
        ((classEFC_SET_GENERATOR_MAIN *)pEfc)->efc_set_generator_main_move_area();
        break;
    case 24:
        ((classEFC_SET_GENERATOR_MAIN *)pEfc)->efc_set_generator_main_move_area();
        break;
    case 25:
        ((classEFC_SET_GENERATOR_MAIN *)pEfc)->efc_set_pckt_gen_move_area();
        break;
    case 26:
        ((classEFC_SET_GENERATOR_MAIN *)pEfc)->efc_set_pckt_gen_move_area();
        break;
    case 32:
        ((classEFC_SET_STAND *)pEfc)->efc_set_stand_move_event();
        break;
    case 33:
        ((classEFC_SET_GENERATOR_MAIN *)pEfc)->efc_set_generator_main_move_event();
        break;
    case 34:
        ((classEFC_SET_POLYGON *)pEfc)->efc_set_polygon_move_event();
        break;
    case 35:
        ((classEFC_SET_STAND *)pEfc)->efc_set_polyline_move_event();
        break;
    case 36:
        ((classEFC_SET_PARTICLE *)pEfc)->efc_set_particle_move_event();
        break;
    case 37:
        ((classEFC_SET_GENERATOR_MAIN *)pEfc)->efc_set_pckt_gen_move_event();
        break;
    case 38:
        ((classEFC_SET_GENERATOR_MAIN *)pEfc)->efc_set_pckt_gen_move_event();
        break;
    case 39:
        ((classEFC_SET_GENERATOR_MAIN *)pEfc)->efc_set_generator_main_move_event();
        break;
    case 40:
        ((classEFC_SET_GENERATOR_MAIN *)pEfc)->efc_set_generator_main_move_event();
        break;
    case 41:
        ((classEFC_SET_GENERATOR_MAIN *)pEfc)->efc_set_pckt_gen_move_event();
        break;
    case 42:
        ((classEFC_SET_GENERATOR_MAIN *)pEfc)->efc_set_pckt_gen_move_event();
        break;
    case 48:
        if (!((classEFC_SET_GENERATOR_SUB *)pEfc)->efc_set_generator_sub_move_common()) {
            pEfc->mStatus |= 0x8000;
            break;
        }
        {
            short *pRadius = &pEfc->mRadius;
            int r = pEfc->mRadius + pEfc->mac;
            if (r <= 0) {
                pEfc->mStatus |= 0x8000;
                break;
            }
            *pRadius = r;
            pEfc->mAngle = (unsigned short)(pEfc->mAngle + pEfc->m9e) & 0xfff;
        }
        break;
    case 49:
        ((classEFC_SET_GENERATOR_SUB *)pEfc)->efc_set_kfrm_gen_sub_move();
        break;
    case 50:
        ((classEFC_SET_GENERATOR_SUB *)pEfc)->efc_set_path_gen_sub_move();
        break;
    }
}

#endif
