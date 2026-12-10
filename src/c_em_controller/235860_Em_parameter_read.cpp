// Recovered from c_em_controller.cpp: Em_parameter_read at 0x235860, 7104 bytes.

#ifndef RECOVERED_EM_PARAMETER_READ_CPP
#define RECOVERED_EM_PARAMETER_READ_CPP

#include "include/vu0.h"

class classCHARACTER;
class classEMNPC_CORE;
class classENEMY_MAN;
class classWORK_CORE;
class classEM_CONTROLLER {
public:
    char pad1596[1596];
    signed char f1596;
    char pad1598[1];
    signed char f1598;
    char pad1600[1];
    classWORK_CORE * f1600;
    char pad1612[8];
    float f1612;
    float f1616;
    short f1620;
    short f1622;
    char pad1625[1];
    signed char f1625;
    char pad1628[2];
    float f1628;
    float f1632;
    char pad1651[15];
    signed char f1651;
    char pad1656[4];
    short f1656;
    short f1658;
    float f1660;
    char pad1692[28];
    classWORK_CORE * f1692;
    classWORK_CORE * f1696;
    classWORK_CORE * f1700;
    char pad1712[8];
    classWORK_CORE * f1712;
    char pad1728[12];
    float f1728[4];
    char pad1776[32];
    float f1776[4];
    char pad1796[4];
    unsigned short f1796;
    unsigned short f1798;
    char pad1804[4];
    signed char f1804;
    signed char f1805;
    signed char f1806;
    char pad2067[260];
    signed char f2067;
    char pad2080[12];
    float f2080[4];
    char pad2955[859];
    signed char f2955;
    char pad2958[2];
    signed char f2958;
    signed char f2959;
    char pad2964[4];
    int * f2964;
    char pad2977[9];
    signed char f2977;
    short f2978;
    short f2980;
    char pad2988[6];
    short f2988;
    signed char f2990;
    unsigned char f2991;
    signed long f2992;
    signed long f3000;
    signed char f3008;
};

class classEM_CTRLCODE {
public:
    classEM_CONTROLLER *mpReleation_adr;
};

extern unsigned long DAT_004587f0[];
extern unsigned long DAT_00458ad0[];
extern int DAT_004e7ce0 __attribute__((section(".data")));
extern classWORK_CORE *DAT_004e6e60 __attribute__((section(".data")));
extern unsigned char DAT_004be304 __attribute__((section(".data")));
extern unsigned char DAT_00551401 __attribute__((section(".data")));
extern short DAT_004be2e0 __attribute__((section(".data")));
extern signed char DAT_004e7cff __attribute__((section(".data")));
extern short DAT_004e7cf4 __attribute__((section(".data")));
extern short DAT_004f573e __attribute__((section(".data")));
extern short DAT_004f5488 __attribute__((section(".data")));
extern unsigned short DAT_004be2e8 __attribute__((section(".data")));
extern signed char DAT_004e7e9e __attribute__((section(".data")));
extern signed char DAT_004e7e97 __attribute__((section(".data")));
extern signed char DAT_004e7ea0 __attribute__((section(".data")));

extern "C" {
float Emc_env_my_wep_distance_get(classEM_CONTROLLER *, int);
float Emc_env_setpos_dist_calc(classEM_CONTROLLER *);
float Emc_env_target_dist_calc(classEM_CONTROLLER *, classWORK_CORE *, int);
float Emc_env_target_wep_distance_get(classWORK_CORE *, int);
float Vu0_distance(float *, float *);
int Emc_env_alert_check_flag_get(classEM_CONTROLLER *);
int Emc_env_alert_off_ok_flag_get(classEM_CONTROLLER *);
int Emc_env_away_req_flag_get(classEM_CONTROLLER *);
int Emc_env_battle_permit_flag_get(classEM_CONTROLLER *);
int Emc_env_carry_check(classEM_CONTROLLER *);
int Emc_env_couter_check_count_get(classEM_CONTROLLER *);
int Emc_env_ctrl_attr2_get(classEM_CONTROLLER *);
int Emc_env_ctrl_attr_get(classEM_CONTROLLER *);
int Emc_env_damage_ang_calc(classEM_CONTROLLER *);
int Emc_env_damage_dir_get(classEM_CONTROLLER *);
int Emc_env_damage_point_rate_get(classEM_CONTROLLER *);
int Emc_env_down_timer_get(classEM_CONTROLLER *);
int Emc_env_fracture_flag_get(classEM_CONTROLLER *);
int Emc_env_head_move_flag_get(classEM_CONTROLLER *);
int Emc_env_life_get(classEM_CONTROLLER *);
int Emc_env_life_max_get(classEM_CONTROLLER *);
int Emc_env_map_color_get(classEM_CONTROLLER *);
int Emc_env_muteki_flag_get(classEM_CONTROLLER *);
int Emc_env_my_area_get(classEM_CONTROLLER *);
int Emc_env_parts_group_rest_flag_get(classEM_CONTROLLER *);
int Emc_env_pos_ang_calc(classEM_CONTROLLER *, float *);
int Emc_env_pos_dir_calc(classEM_CONTROLLER *, float *);
int Emc_env_pos_get(classEM_CONTROLLER *, float *);
int Emc_env_set_no_get(classEM_CONTROLLER *);
int Emc_env_stolen_info_get(classEM_CONTROLLER *);
int Emc_env_sub_type_get(classEM_CONTROLLER *);
int Emc_env_suspicion_level_get(classEM_CONTROLLER *);
int Emc_env_talk_check_flag_get(classEM_CONTROLLER *);
int Emc_env_talk_mask_flag_get(classEM_CONTROLLER *);
int Emc_env_target_ang_calc(classEM_CONTROLLER *, classWORK_CORE *);
int Emc_env_target_char_group_get(classWORK_CORE *);
int Emc_env_target_dir_calc(classEM_CONTROLLER *, classWORK_CORE *);
int Emc_env_target_dir_diff_calc(classEM_CONTROLLER *, classWORK_CORE *);
int Emc_env_target_layer_get(classWORK_CORE *);
int Emc_env_target_location_check(classEM_CONTROLLER *, classCHARACTER *, float);
int Emc_env_total_damage_get(classEM_CONTROLLER *);
int Emc_env_total_damage_init_time_get(classEM_CONTROLLER *);
int Emc_env_view_camera_flag_get(classEM_CONTROLLER *);
int Emc_env_wall_touch_check(classEM_CONTROLLER *);
int Emc_env_weapon_break_flag_get(classEM_CONTROLLER *);
int Emc_env_weapon_point_calc(classEM_CONTROLLER *);
int Emc_env_wep_equip_req_check(classEM_CONTROLLER *);
int Emc_env_wep_life_ratio_get(classWORK_CORE *, int);
int atck_permit_check(classENEMY_MAN *, classEMNPC_CORE *);
int live_num_get(classENEMY_MAN *, int);
int weapon_point_calc(classEM_CONTROLLER *, classCHARACTER *);
short Emc_env_msg_no_get(classEM_CONTROLLER *);
signed long Emc_env_target_wep_equip_type_get(classWORK_CORE *, int);
unsigned int Emc_env_char_group_get(classWORK_CORE *);
unsigned int Emc_env_manage_flag_get(classEM_CONTROLLER *);
unsigned int Emc_env_obj_attr_get(classEM_CONTROLLER *);
unsigned int Emc_env_room_gimmick_get(classEM_CONTROLLER *);
}

inline unsigned long Emc_condition_convert(unsigned long cond, int which)
{
    unsigned long *e;
    unsigned long acc;
    acc = 0;
    if (which == 0) {
        e = DAT_004587f0;
    }
    else {
        e = DAT_00458ad0;
    }
    while (*e != 0) {
        if ((cond & e[0]) != 0) {
            acc |= 1UL << e[1];
        }
        e += 2;
    }
    return acc;
}

#define M(T, o) (*(T *)((char *)pCtrl + (o)))
#define W(o) M(classWORK_CORE *, o)
#define F(p, o) (*(unsigned long *)((char *)(p) + (o)))
#define PLAYER DAT_004e6e60
#define ABS(x) ((x) < 0 ? -(x) : (x))

int Em_parameter_read(classEM_CTRLCODE *pEmc, signed long *pIbuff, float *pFbuff, int id)
{
    classEM_CONTROLLER *pCtrl;
    char *pWep;
    char *pOm;
    int d0;
    int d1;
    sceVu0FVECTOR vec0;

    pCtrl = pEmc->mpReleation_adr;
    switch (id - 80) {
    case 0:
        *pFbuff = Emc_env_target_dist_calc(pCtrl, pCtrl->f1712, 0);
        return 2;
    case 1:
        *pIbuff = Emc_env_target_dir_calc(pCtrl, pCtrl->f1712);
        return 1;
    case 2:
        *pIbuff = Emc_env_target_ang_calc(pCtrl, pCtrl->f1712);
        return 1;
    case 3:
        *pIbuff = ABS(Emc_env_target_ang_calc(pCtrl, pCtrl->f1712));
        return 1;
    case 4:
        *pIbuff = DAT_004be304;
        return 1;
    case 5:
        *pIbuff = pCtrl->f3008;
        return 1;
    case 6:
        *pIbuff = DAT_00551401;
        return 1;
    case 16:
        *pIbuff = Emc_env_char_group_get(pCtrl->f1692);
        return 1;
    case 17:
        *pIbuff = pCtrl->f2988;
        return 1;
    case 18:
        *pIbuff = 0;
        if (pCtrl->f1692) *pIbuff = Emc_condition_convert(F(pCtrl->f1692, 32), 0) & ~Emc_condition_convert(F(pCtrl->f1692, 40), 0);
        return 1;
    case 19:
        *pIbuff = pCtrl->f2992;
        return 1;
    case 20:
        *pIbuff = Emc_condition_convert(F(PLAYER, 32), 0) & ~Emc_condition_convert(F(PLAYER, 40), 0);
        return 1;
    case 21:
        *pIbuff = Emc_env_couter_check_count_get(pCtrl);
        return 1;
    case 22:
        *pIbuff = DAT_004be2e0;
        return 1;
    case 23:
        *pIbuff = Emc_env_char_group_get(pCtrl->f1600);
        return 1;
    case 24:
        *pIbuff = Emc_env_damage_point_rate_get(pCtrl) * 100 / 256;
        return 1;
    case 25:
        *pIbuff = Emc_env_away_req_flag_get(pCtrl);
        return 1;
    case 26:
        *pIbuff = Emc_env_alert_check_flag_get(pCtrl);
        return 1;
    case 27:
        *pIbuff = Emc_env_alert_off_ok_flag_get(pCtrl);
        return 1;
    case 28:
        *pIbuff = DAT_004e7cff;
        return 1;
    case 29:
        *pIbuff = pCtrl->f2991;
        return 1;
    case 30:
        if (pCtrl->f1700) {
            char *pP = (char *)PLAYER;
            if (pP) { *pFbuff = Vu0_distance((float *)((char *)pCtrl->f1700 + 144), (float *)(pP + 144)); goto f2; }
        }
        *pFbuff = 0.0f;
    f2:
        return 2;
    case 31:
        if (pCtrl->f1596 == 1) {
            *pIbuff = 0;
            if (pCtrl->f1600 && (*(int *)((char *)pCtrl->f1600 + 80) & 0x1000000)) *pIbuff = 1;
        }
        else *pIbuff = 1;
        return 1;
    case 32:
        *pIbuff = Emc_env_view_camera_flag_get(pCtrl);
        return 1;
    case 33:
        *pIbuff = Emc_env_map_color_get(pCtrl);
        return 1;
    case 34:
        *pIbuff = 0;
        if (pCtrl->f1692) *pIbuff = Emc_condition_convert(F(pCtrl->f1692, 48), 1);
        return 1;
    case 35:
        *pIbuff = 0;
        if (pCtrl->f1600) *pIbuff = Emc_condition_convert(F(pCtrl->f1600, 48), 1);
        return 1;
    case 36:
        *pIbuff = 0;
        if (pCtrl->f1696) *pIbuff = Emc_condition_convert(F(pCtrl->f1696, 48), 1);
        return 1;
    case 37:
        *pIbuff = Emc_condition_convert(F(PLAYER, 48), 1);
        return 1;
    case 38:
        *pIbuff = 0;
        if (pCtrl->f1692) *pIbuff = Emc_condition_convert(F(pCtrl->f1692, 48), 1) & ~Emc_condition_convert(F(pCtrl->f1692, 56), 1);
        return 1;
    case 39:
        *pIbuff = pCtrl->f3000;
        return 1;
    case 40:
        *pIbuff = Emc_condition_convert(F(PLAYER, 48), 1) & ~Emc_condition_convert(F(PLAYER, 56), 1);
        return 1;
    case 41:
        *pIbuff = Emc_env_target_dir_diff_calc(pCtrl, pCtrl->f1692);
        return 1;
    case 42:
        *pIbuff = ABS(Emc_env_target_dir_diff_calc(pCtrl, pCtrl->f1692));
        return 1;
    case 43:
        *pIbuff = Emc_env_room_gimmick_get(pCtrl);
        return 1;
    case 44:
        *pIbuff = DAT_004e7cf4;
        return 1;
    case 45:
        *pIbuff = Emc_env_obj_attr_get(pCtrl);
        return 1;
    case 46:
        *pIbuff = Emc_env_ctrl_attr2_get(pCtrl);
        return 1;
    case 47:
        *pFbuff = Emc_env_target_dist_calc(pCtrl, pCtrl->f1692, 1);
        return 2;
    case 52:
        *pIbuff = pCtrl->f1656;
        return 1;
    case 53:
        *pFbuff = pCtrl->f1660;
        return 2;
    case 54:
        *pIbuff = pCtrl->f1658;
        return 1;
    case 55:
        *pFbuff = Emc_env_target_dist_calc(pCtrl, PLAYER, 1);
        return 2;
    case 56:
        Emc_env_pos_get(pCtrl, vec0);
        *pFbuff = vec0[0];
        return 2;
    case 57:
        Emc_env_pos_get(pCtrl, vec0);
        *pFbuff = vec0[1];
        return 2;
    case 58:
        Emc_env_pos_get(pCtrl, vec0);
        *pFbuff = vec0[2];
        return 2;
    case 59:
        *pIbuff = pCtrl->f1598;
        return 1;
    case 60:
        *pIbuff = Emc_env_life_max_get(pCtrl);
        return 1;
    case 61:
        *pIbuff = ABS(Emc_env_target_ang_calc(pCtrl, pCtrl->f1692));
        return 1;
    case 62:
        *pIbuff = Emc_env_ctrl_attr_get(pCtrl);
        return 1;
    case 63:
        *pIbuff = pCtrl->f2990;
        return 1;
    case 64:
        *pFbuff = pCtrl->f1612;
        return 2;
    case 65:
        *pFbuff = pCtrl->f1616;
        return 2;
    case 66:
        *pIbuff = pCtrl->f1622;
        return 1;
    case 67:
        *pFbuff = pCtrl->f1628;
        return 2;
    case 68:
        *pFbuff = pCtrl->f1632;
        return 2;
    case 69:
        *pIbuff = Emc_env_life_get(pCtrl);
        return 1;
    case 70:
        d0 = Emc_env_life_get(pCtrl);
        d1 = Emc_env_life_max_get(pCtrl);
        *pIbuff = d0 * 100 / d1;
        return 1;
    case 71:
        *pIbuff = Emc_env_muteki_flag_get(pCtrl);
        return 1;
    case 72:
        *pIbuff = Emc_env_sub_type_get(pCtrl);
        return 1;
    case 73:
        *pIbuff = Emc_env_my_area_get(pCtrl);
        return 1;
    case 74:
        *pIbuff = Emc_env_set_no_get(pCtrl);
        return 1;
    case 75:
        *pIbuff = pCtrl->f2955;
        return 1;
    case 76:
        *pIbuff = ~Emc_env_parts_group_rest_flag_get(pCtrl);
        return 1;
    case 77:
        *pIbuff = Emc_env_manage_flag_get(pCtrl);
        return 1;
    case 78:
        *pIbuff = pCtrl->f1796;
        return 1;
    case 79:
        *pIbuff = pCtrl->f1798;
        return 1;
    case 80:
        *pIbuff = DAT_004f573e;
        return 1;
    case 81:
        *pIbuff = DAT_004f5488;
        return 1;
    case 82:
        *pIbuff = Emc_env_msg_no_get(pCtrl);
        return 1;
    case 83:
        *pIbuff = Emc_env_talk_mask_flag_get(pCtrl);
        return 1;
    case 84:
        if (pCtrl->f2964) *pIbuff = pCtrl->f2964[1];
        else *pIbuff = 0;
        return 1;
    case 85:
        if (pCtrl->f2964 == 0) break;
        *pIbuff = *(unsigned short *)pCtrl->f2964;
        return 1;
    case 86:
        *pIbuff = pCtrl->f2977;
        return 1;
    case 87:
        *pIbuff = Emc_env_total_damage_get(pCtrl);
        return 1;
    case 88:
        *pIbuff = Emc_env_total_damage_init_time_get(pCtrl);
        return 1;
    case 89:
        *pIbuff = Emc_env_down_timer_get(pCtrl);
        return 1;
    case 90:
        *pIbuff = Emc_env_suspicion_level_get(pCtrl);
        return 1;
    case 91:
        *pIbuff = pCtrl->f1804;
        return 1;
    case 92:
        *pIbuff = DAT_004f573e;
        return 1;
    case 93:
        *pIbuff = DAT_004f5488;
        return 1;
    case 94:
        *pIbuff = pCtrl->f1805;
        return 1;
    case 95:
        *pIbuff = Emc_env_weapon_break_flag_get(pCtrl);
        return 1;
    case 96:
        *pIbuff = Emc_env_head_move_flag_get(pCtrl);
        return 1;
    case 97:
        *pIbuff = Emc_env_stolen_info_get(pCtrl);
        return 1;
    case 98:
        *pIbuff = Emc_env_talk_check_flag_get(pCtrl);
        return 1;
    case 99:
        *pIbuff = pCtrl->f1806;
        return 1;
    case 100:
        *pIbuff = pCtrl->f2958;
        return 1;
    case 101:
        *pIbuff = pCtrl->f2067;
        return 1;
    case 102:
        *pIbuff = Emc_env_battle_permit_flag_get(pCtrl);
        return 1;
    case 103:
        if (pCtrl->f1596 == 1 && pCtrl->f1600) {
            *pIbuff = atck_permit_check((classENEMY_MAN *)&DAT_004e7ce0, (classEMNPC_CORE *)pCtrl->f1600);
            return 1;
        }
        *pIbuff = 1;
        return 1;
    case 104:
        *pIbuff = pCtrl->f2959;
        return 1;
    case 105:
        *pIbuff = Emc_env_fracture_flag_get(pCtrl);
        return 1;
    case 106:
        if (pCtrl->f1600) *pIbuff = Emc_env_target_wep_equip_type_get(pCtrl->f1600, 0);
        else *pIbuff = 0;
        return 1;
    case 107:
        if (pCtrl->f1600) *pIbuff = Emc_env_target_wep_equip_type_get(pCtrl->f1600, 1);
        else *pIbuff = 0;
        return 1;
    case 108:
        if (pCtrl->f1600) *pIbuff = Emc_env_target_wep_equip_type_get(pCtrl->f1692, 0);
        else *pIbuff = 0;
        return 1;
    case 109:
        if (pCtrl->f1600) *pIbuff = Emc_env_target_wep_equip_type_get(pCtrl->f1692, 1);
        else *pIbuff = 0;
        return 1;
    case 110:
        *pIbuff = pCtrl->f1620;
        return 1;
    case 111:
        *pIbuff = pCtrl->f1651;
        return 1;
    case 112:
        *pIbuff = Emc_env_weapon_point_calc(pCtrl);
        return 1;
    case 113:
        *pIbuff = 0;
        if (pCtrl->f1692) *pIbuff = weapon_point_calc(pCtrl, (classCHARACTER *)pCtrl->f1692);
        return 1;
    case 114:
        *pIbuff = 0;
        if (pCtrl->f1692) *pIbuff = Emc_env_target_location_check(pCtrl, (classCHARACTER *)pCtrl->f1692, pCtrl->f1628);
        return 1;
    case 115:
        *pIbuff = 0;
        if (pCtrl->f1692) *pIbuff = Emc_condition_convert(F(pCtrl->f1692, 32), 0);
        return 1;
    case 116:
        *pIbuff = Emc_env_wep_equip_req_check(pCtrl);
        return 1;
    case 117:
        *pFbuff = Emc_env_target_dist_calc(pCtrl, pCtrl->f1692, 0);
        return 2;
    case 118:
        *pIbuff = Emc_env_target_dir_calc(pCtrl, pCtrl->f1692);
        return 1;
    case 119:
        *pIbuff = Emc_env_target_ang_calc(pCtrl, pCtrl->f1692);
        return 1;
    case 120:
        *pFbuff = Emc_env_target_dist_calc(pCtrl, pCtrl->f1700, 0);
        return 2;
    case 121:
        *pIbuff = Emc_env_target_dir_calc(pCtrl, pCtrl->f1700);
        return 1;
    case 122:
        *pIbuff = Emc_env_target_ang_calc(pCtrl, pCtrl->f1700);
        return 1;
    case 123:
        *pFbuff = Emc_env_target_dist_calc(pCtrl, PLAYER, 0);
        return 2;
    case 124:
        *pIbuff = 255;
        if (pCtrl->f1712) {
            switch (*((unsigned char *)pCtrl->f1712 + 1)) {
            case 0: case 1: case 2: case 4: case 8:
                *pIbuff = *((unsigned char *)pCtrl->f1712 + 1104);
                break;
            case 64: case 65: case 66: case 68: case 72:
                *pIbuff = *((unsigned char *)pCtrl->f1712 + 132);
                break;
            }
        }
        return 1;
    case 125:
        *pIbuff = 255;
        if (pCtrl->f1712) *pIbuff = *((unsigned char *)pCtrl->f1712 + 1);
        return 1;
    case 126:
        *pIbuff = 0;
        if (pCtrl->f1712 && *((unsigned char *)pCtrl->f1712 + 1) == 8 && *((unsigned char *)pCtrl->f1712 + 1706)) *pIbuff = 1;
        return 1;
    case 127:
        *pFbuff = Emc_env_my_wep_distance_get(pCtrl, 0);
        return 2;
    case 128:
        *pFbuff = Emc_env_my_wep_distance_get(pCtrl, 1);
        return 2;
    case 129:
        *pFbuff = Emc_env_target_wep_distance_get(pCtrl->f1692, 0);
        return 2;
    case 130:
        *pFbuff = Emc_env_target_wep_distance_get(pCtrl->f1692, 1);
        return 2;
    case 131:
        *pFbuff = Emc_env_target_wep_distance_get(PLAYER, 0);
        return 2;
    case 132:
        *pFbuff = Emc_env_target_wep_distance_get(PLAYER, 1);
        return 2;
    case 133:
        *pFbuff = Emc_env_setpos_dist_calc(pCtrl);
        return 2;
    case 134:
        *pIbuff = 0;
        if (pCtrl->f1600) *pIbuff = Emc_condition_convert(F(pCtrl->f1600, 32), 0);
        return 1;
    case 135:
        *pIbuff = Emc_env_pos_dir_calc(pCtrl, pCtrl->f2080);
        return 1;
    case 136:
        *pIbuff = Emc_env_pos_ang_calc(pCtrl, pCtrl->f2080);
        return 1;
    case 137:
        *pIbuff = pCtrl->f1625;
        return 1;
    case 138:
        if (pCtrl->f1692) *pIbuff = (signed long)*((unsigned char *)pCtrl->f1692 + 1) << 8 | (int)*((unsigned char *)pCtrl->f1692 + 2);
        else *pIbuff = 0xffff;
        return 1;
    case 139:
        *pIbuff = 0;
        pOm = (char *)pCtrl->f1692;
        if (pOm) {
            switch (*((unsigned char *)pOm + 1)) {
            case 0: case 1: case 2:
                pWep = *(char **)(pOm + 1308);
                if (pWep) *pIbuff |= F(pWep, 1256);
                pWep = *(char **)(pOm + 1312);
                if (pWep) *pIbuff |= F(pWep, 1256);
                *pIbuff &= 0x3000000000000000;
                break;
            }
        }
        return 1;
    case 140:
        *pIbuff = ABS(Emc_env_target_ang_calc(pCtrl, pCtrl->f1700));
        return 1;
    case 141:
        *pIbuff = Emc_env_pos_dir_calc(pCtrl, pCtrl->f1728);
        return 1;
    case 142:
        *pIbuff = Emc_env_pos_ang_calc(pCtrl, pCtrl->f1728);
        return 1;
    case 143:
        *pIbuff = ABS(Emc_env_pos_ang_calc(pCtrl, pCtrl->f1728));
        return 1;
    case 144:
        *pIbuff = Emc_env_damage_dir_get(pCtrl);
        return 1;
    case 145:
        *pIbuff = Emc_env_damage_ang_calc(pCtrl);
        return 1;
    case 146:
        *pIbuff = ABS(Emc_env_damage_ang_calc(pCtrl));
        return 1;
    case 147:
        *pFbuff = Emc_env_target_dist_calc(pCtrl, pCtrl->f1696, 0);
        return 2;
    case 148:
        *pIbuff = Emc_env_target_dir_calc(pCtrl, pCtrl->f1696);
        return 1;
    case 149:
        *pIbuff = Emc_env_target_ang_calc(pCtrl, pCtrl->f1696);
        return 1;
    case 150:
        *pIbuff = ABS(Emc_env_target_ang_calc(pCtrl, pCtrl->f1696));
        return 1;
    case 151:
        *pIbuff = 0;
        if (pCtrl->f1696) *pIbuff = Emc_condition_convert(F(pCtrl->f1696, 32), 0);
        return 1;
    case 152:
        *pIbuff = 0;
        if (pCtrl->f1692) {
            switch (*((unsigned char *)pCtrl->f1692 + 1)) {
            case 0: case 1: case 2:
                if (*(int *)((char *)pCtrl->f1692 + 1348)) *pIbuff |= F(*(int *)((char *)pCtrl->f1692 + 1348), 1256);
                *pIbuff &= 0x3000000000000000;
                break;
            }
        }
        return 1;
    case 153:
        *pIbuff = *(short *)((char *)PLAYER + 898);
        return 1;
    case 154:
        *pIbuff = *(short *)((char *)PLAYER + 898) * 100 / *(short *)((char *)PLAYER + 896);
        return 1;
    case 155:
        *pIbuff = Emc_env_wall_touch_check(pCtrl);
        return 1;
    case 156:
        *pIbuff = Emc_env_carry_check(pCtrl);
        return 1;
    case 157:
        *pIbuff = DAT_004be2e8;
        return 1;
    case 158:
        Emc_env_pos_get(pCtrl, vec0);
        *pFbuff = Vu0_distance(vec0, pCtrl->f1776);
        return 2;
    case 159:
        *pIbuff = Emc_env_wep_life_ratio_get(pCtrl->f1600, 0);
        return 1;
    case 160:
        *pIbuff = Emc_env_wep_life_ratio_get(pCtrl->f1600, 1);
        return 1;
    case 161:
        *pIbuff = live_num_get((classENEMY_MAN *)&DAT_004e7ce0, -1);
        return 1;
    case 162:
        d0 = Emc_env_char_group_get(pCtrl->f1600);
        if (d0 == -1) *pIbuff = 0;
        else *pIbuff = live_num_get((classENEMY_MAN *)&DAT_004e7ce0, d0);
        return 1;
    case 163:
        d0 = Emc_env_target_char_group_get(pCtrl->f1600);
        *pIbuff = 0;
        for (d1 = 0; d1 < 6; d1++) {
            if (d0 & (1 << d1)) *pIbuff += live_num_get((classENEMY_MAN *)&DAT_004e7ce0, d1);
        }
        return 1;
    case 164:
        *pIbuff = live_num_get((classENEMY_MAN *)&DAT_004e7ce0, 1);
        return 1;
    case 165:
        *pIbuff = live_num_get((classENEMY_MAN *)&DAT_004e7ce0, 2);
        return 1;
    case 166:
        *pIbuff = live_num_get((classENEMY_MAN *)&DAT_004e7ce0, 3);
        return 1;
    case 167:
        *pIbuff = Emc_condition_convert(F(PLAYER, 32), 0);
        return 1;
    case 168:
        *pIbuff = pCtrl->f2978;
        return 1;
    case 169:
        *pIbuff = pCtrl->f2980;
        return 1;
    case 170:
        *pIbuff = -1;
        if (pCtrl->f1700) *pIbuff = *((signed char *)pCtrl->f1700 + 919);
        return 1;
    case 171:
        *pIbuff = Emc_env_target_layer_get(pCtrl->f1600);
        return 1;
    case 172:
        *pIbuff = Emc_env_target_layer_get(pCtrl->f1692);
        return 1;
    case 173:
        if (pCtrl->f1700) *pIbuff = F(pCtrl->f1700, 1256);
        else *pIbuff = 0;
        return 1;
    case 174:
        if (pCtrl->f1692 != PLAYER) *pIbuff = DAT_004e7e9e != 0;
        else *pIbuff = 0;
        return 1;
    case 175:
        if (pCtrl->f1692 == PLAYER) *pIbuff = DAT_004e7e97 >= DAT_004e7ea0;
        else *pIbuff = 0;
        return 1;
    }
    return 0;
}

#endif
