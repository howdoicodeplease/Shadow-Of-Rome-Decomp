// Recovered from c_efc02.cpp: Efc02 at 0x191220, 1072 bytes.
// Efc02

// Recovered from c_efc02.cpp: Efc02 at 0x191220, 1072 bytes.
// Efc02: the move entry of the type 02 effects. The effect's kind picks
// the mover: stand, generator, polygon, polyline, particle and packet
// generator kinds, each in a normal, an area and an event flavour, plus the
// two sub generators. Kinds that hang on something first work out their
// position; when what they hang on is gone the effect is flagged to end.

#ifndef RECOVERED_EFC02_CPP
#define RECOVERED_EFC02_CPP

#include "include/vu0.h"

class classEFFECT {
public:
    unsigned char _pad_0[3];
    unsigned char mKind;            // +0x03
    unsigned char _pad_4[0xc];
    unsigned short mStatus;         // +0x10
    unsigned char _pad_12[0x2e];
    void *mpCon;                    // +0x40
    unsigned char _pad_44[0xc];
    sceVu0FVECTOR mPos;             // +0x50
    unsigned char _pad_60[0x20];
    sceVu0FVECTOR mPos2;            // +0x80
    unsigned char _pad_90[4];
    unsigned char mMat_no;          // +0x94
    unsigned char mCalc_flag;       // +0x95
    unsigned char _pad_96[0x12];
    unsigned char mMat_no2;         // +0xa8
    unsigned char mCalc_flag2;      // +0xa9
    unsigned char mMat_no3;         // +0xaa
    unsigned char mCalc_flag3;      // +0xab
};

extern "C" unsigned int calc_efc_con_set_pos(classEFFECT *, unsigned char, unsigned char, float *);
extern "C" void efc_con_set_generator_main_move(classEFFECT *);
extern "C" void efc_con_set_generator_main_move_area(classEFFECT *);
extern "C" void efc_con_set_generator_main_move_event(classEFFECT *);
extern "C" void efc_con_set_pckt_gen_move(classEFFECT *);
extern "C" void efc_con_set_pckt_gen_move_area(classEFFECT *);
extern "C" void efc_con_set_pckt_gen_move_event(classEFFECT *);
extern "C" void efc_con_set_polygon_move(classEFFECT *);
extern "C" void efc_con_set_polygon_move_area(classEFFECT *);
extern "C" void efc_con_set_polygon_move_event(classEFFECT *);
extern "C" void efc_con_set_polyline_move(classEFFECT *);
extern "C" void efc_con_set_polyline_move_area(classEFFECT *);
extern "C" void efc_con_set_polyline_move_event(classEFFECT *);
extern "C" void efc_set_generator_sub_move(classEFFECT *);
extern "C" void efc_set_particle_move(classEFFECT *);
extern "C" void efc_set_particle_move_area(classEFFECT *);
extern "C" void efc_set_particle_move_event(classEFFECT *);
extern "C" void efc_set_path_gen_sub_move(classEFFECT *);
extern "C" void efc_set_stand_move(classEFFECT *);
extern "C" void efc_set_stand_move_area(classEFFECT *);
extern "C" void efc_set_stand_move_event(classEFFECT *);

void Efc02(classEFFECT *pEfc)
{
    switch (pEfc->mKind) {
    case 0:
        if (pEfc->mpCon && !calc_efc_con_set_pos(pEfc, pEfc->mMat_no, pEfc->mCalc_flag, pEfc->mPos)) {
            pEfc->mStatus |= 0x8000;
            break;
        }
        efc_set_stand_move(pEfc);
        break;
    case 1:
        efc_con_set_generator_main_move(pEfc);
        break;
    case 2:
        efc_con_set_polygon_move(pEfc);
        break;
    case 3:
        efc_con_set_polyline_move(pEfc);
        break;
    case 4:
        if (pEfc->mpCon && !calc_efc_con_set_pos(pEfc, pEfc->mMat_no2, pEfc->mCalc_flag2, pEfc->mPos)) {
            pEfc->mStatus |= 0x8000;
            break;
        }
        efc_set_particle_move(pEfc);
        break;
    case 5:
        efc_con_set_pckt_gen_move(pEfc);
        break;
    case 6:
        efc_con_set_pckt_gen_move(pEfc);
        break;
    case 7:
        efc_con_set_generator_main_move(pEfc);
        break;
    case 8:
        efc_con_set_generator_main_move(pEfc);
        break;
    case 9:
        efc_con_set_pckt_gen_move(pEfc);
        break;
    case 10:
        efc_con_set_pckt_gen_move(pEfc);
        break;
    case 16:
        if (pEfc->mpCon && !calc_efc_con_set_pos(pEfc, pEfc->mMat_no, pEfc->mCalc_flag, pEfc->mPos)) {
            pEfc->mStatus |= 0x8000;
            break;
        }
        efc_set_stand_move_area(pEfc);
        break;
    case 17:
        efc_con_set_generator_main_move_area(pEfc);
        break;
    case 18:
        efc_con_set_polygon_move_area(pEfc);
        break;
    case 19:
        efc_con_set_polyline_move_area(pEfc);
        break;
    case 20:
        if (pEfc->mpCon && !calc_efc_con_set_pos(pEfc, pEfc->mMat_no2, pEfc->mCalc_flag2, pEfc->mPos)) {
            pEfc->mStatus |= 0x8000;
            break;
        }
        efc_set_particle_move_area(pEfc);
        break;
    case 21:
        efc_con_set_pckt_gen_move_area(pEfc);
        break;
    case 22:
        efc_con_set_pckt_gen_move_area(pEfc);
        break;
    case 23:
        efc_con_set_generator_main_move_area(pEfc);
        break;
    case 24:
        efc_con_set_generator_main_move_area(pEfc);
        break;
    case 25:
        efc_con_set_pckt_gen_move_area(pEfc);
        break;
    case 26:
        efc_con_set_pckt_gen_move_area(pEfc);
        break;
    case 32:
        if (pEfc->mpCon && !calc_efc_con_set_pos(pEfc, pEfc->mMat_no, pEfc->mCalc_flag, pEfc->mPos)) {
            pEfc->mStatus |= 0x8000;
            break;
        }
        efc_set_stand_move_event(pEfc);
        break;
    case 33:
        efc_con_set_generator_main_move_event(pEfc);
        break;
    case 34:
        efc_con_set_polygon_move_event(pEfc);
        break;
    case 35:
        efc_con_set_polyline_move_event(pEfc);
        break;
    case 36:
        if (pEfc->mpCon && !calc_efc_con_set_pos(pEfc, pEfc->mMat_no2, pEfc->mCalc_flag2, pEfc->mPos)) {
            pEfc->mStatus |= 0x8000;
            break;
        }
        efc_set_particle_move_event(pEfc);
        break;
    case 37:
        efc_con_set_pckt_gen_move_event(pEfc);
        break;
    case 38:
        efc_con_set_pckt_gen_move_event(pEfc);
        break;
    case 39:
        efc_con_set_generator_main_move_event(pEfc);
        break;
    case 40:
        efc_con_set_generator_main_move_event(pEfc);
        break;
    case 41:
        efc_con_set_pckt_gen_move_event(pEfc);
        break;
    case 42:
        efc_con_set_pckt_gen_move_event(pEfc);
        break;
    case 48:
        if (pEfc->mpCon && !calc_efc_con_set_pos(pEfc, pEfc->mMat_no3, pEfc->mCalc_flag3, pEfc->mPos)) {
            pEfc->mStatus |= 0x8000;
            break;
        }
        efc_set_generator_sub_move(pEfc);
        break;
    case 50:
        if (pEfc->mpCon && !calc_efc_con_set_pos(pEfc, pEfc->mMat_no3, pEfc->mCalc_flag3, pEfc->mPos2)) {
            pEfc->mStatus |= 0x8000;
            break;
        }
        efc_set_path_gen_sub_move(pEfc);
        break;
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 27:
    case 28:
    case 29:
    case 30:
    case 31:
    case 43:
    case 44:
    case 45:
    case 46:
    case 47:
    case 49:
        break;
    }
}

#endif
