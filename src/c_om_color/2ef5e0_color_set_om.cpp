// Recovered from c_om_color.cpp: color_set_om at 0x2ef5e0, 220 bytes.
// small thread clean C: twin of color_set_act

#ifndef RECOVERED_COLOR_SET_OM_CPP
#define RECOVERED_COLOR_SET_OM_CPP

// classOM_COLOR::color_set_om  0x2ef5e0  (220 bytes)  from c_om_color.cpp
// Finds the colour block of bank `bank` whose id matches the character's set
// number and applies its per-part base colours to the character's model.
// Twin of color_set_act (0x2ef500).

class classMODEL_BASE;

class classMODEL {
public:
    char pad0[0x68];
    unsigned short mParts_num; // +0x68
};

struct OM_COL_WORK {
    unsigned char id;
    unsigned char num;
    char pad2[2];
    unsigned char rgb[1][4];
};

class classCHARACTER {
public:
    unsigned char _pad_0[5];
    unsigned char mSet_no; // +0x5
    unsigned char _pad_6[0x50 - 6];
    classMODEL mModel; // +0x50
};

class classOM_COLOR {
public:
    char pad0[8];
    OM_COL_WORK *mpCol[1]; // +0x8
    void color_set_om(classCHARACTER *pChar, unsigned int bank);
};

extern "C" void set_parts_base_color(classMODEL *, unsigned int, unsigned int, unsigned int, unsigned int);

void classOM_COLOR::color_set_om(classCHARACTER *pChar, unsigned int bank)
{
    OM_COL_WORK *pCol = mpCol[bank];
    classMODEL *pMod = &pChar->mModel;

    if (pCol == 0 || pChar->mSet_no == 0)
        return;
    for (; pCol->id; pCol = (OM_COL_WORK *)((unsigned char *)pCol + (pCol->num * 4 + 4))) {
        if (pChar->mSet_no == pCol->id) {
            unsigned char *pRgb;
            unsigned int num;
            unsigned int i;

            num = (pMod->mParts_num < pCol->num) ? pMod->mParts_num : pCol->num;
            pRgb = pCol->rgb[0];
            for (i = 0; i < num; i++, pRgb += 4)
                set_parts_base_color(pMod, i, pRgb[0], pRgb[1], pRgb[2]);
            break;
        }
    }
}

#endif
