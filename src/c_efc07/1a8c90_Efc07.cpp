class classEFFECT;

class classEFC07_BLUR {
public:
    void efc0700_normal_weapon_blur();
    void efc0701_special_weapon_blur();
    void efc0702_normal_obj_blur();
};

class classEFC07_LIGHT {
public:
    void efc0708_whip_light_control();
    void efc0709_whip_light_core();
};

void Efc07(classEFFECT *pEfc)
{
    switch (*(unsigned char *)((char *)pEfc + 3)) {
    case 0:
        ((classEFC07_BLUR *)pEfc)->efc0700_normal_weapon_blur();
        break;
    case 1:
        ((classEFC07_BLUR *)pEfc)->efc0701_special_weapon_blur();
        break;
    case 2:
        ((classEFC07_BLUR *)pEfc)->efc0702_normal_obj_blur();
        break;
    case 8:
        ((classEFC07_LIGHT *)pEfc)->efc0708_whip_light_control();
        break;
    case 9:
        ((classEFC07_LIGHT *)pEfc)->efc0709_whip_light_core();
        break;
    }
}
