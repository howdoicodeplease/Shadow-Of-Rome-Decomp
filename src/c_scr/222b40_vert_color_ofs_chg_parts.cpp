// Recovered from c_scr.cpp: vert_color_ofs_chg_parts at 0x222b40, 496 bytes.
// vertex colour offset blend

// Recovered from c_scr.cpp: vert_color_ofs_chg_parts at 0x222b40, 496 bytes.
// Blends each group's vertex colours between the original colours and the
// offset set ofs_no by ratio (8-bit fixed point), writing into the group of
// buffer wb_id. A negative ofs_no restores the original colours, copying
// four colours per quadword.

#ifndef RECOVERED_VERT_COLOR_OFS_CHG_PARTS_CPP
#define RECOVERED_VERT_COLOR_OFS_CHG_PARTS_CPP

union QWORD { __int128 UL128; unsigned long I64[2]; unsigned int I32[4]; };

struct MOD_RGBF {
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char f;
};

struct MOD_SCR_GROUP_TBL {
    unsigned short vert_num;           // +0x00
    unsigned char _pad_2[0x10 - 0x2];
    MOD_RGBF *pRgbf;                   // +0x10
    MOD_RGBF **pRgbf_ofs;              // +0x14
};

struct MOD_GROUP_TBL {
    unsigned char _pad_0[0x10];
    MOD_RGBF *pRgbf;                   // +0x10
    unsigned char _pad_14[0x1c - 0x14];
};

struct MD_PARTS_WORK {
    unsigned char _pad_0;
    unsigned char group_num;           // +0x01
    unsigned char _pad_2[0x14 - 0x2];
    MOD_SCR_GROUP_TBL *(*pGroup)[2];   // +0x14
};

void vert_color_ofs_chg_parts(MD_PARTS_WORK *pParts, MOD_GROUP_TBL *pGroup_mod, int ofs_no, float ratio, int wb_id)
{
    MOD_SCR_GROUP_TBL *pGroup;
    MOD_SCR_GROUP_TBL *pGroup_o;
    int group_no;
    int vert_no;
    MOD_RGBF *pRgbf;
    MOD_RGBF *pRgbf_ori;
    MOD_RGBF *pRgbf_ofs;
    unsigned int r1;
    unsigned int r2;

    r1 = (unsigned int)(256.0f * (1.0f - ratio));
    r2 = (unsigned int)(256.0f * ratio);
    if (ofs_no >= 0) {
        group_no = 0;
        do {
            pGroup = pParts->pGroup[group_no][wb_id];
            pRgbf_ori = pGroup_mod->pRgbf;
            pRgbf_ofs = pGroup->pRgbf_ofs[ofs_no];
            pRgbf = pGroup->pRgbf;
            vert_no = pGroup->vert_num;
            do {
                pRgbf->r = ((pRgbf_ori->r * r1) >> 8) + ((pRgbf_ofs->r * r2) >> 8);
                pRgbf->g = ((pRgbf_ori->g * r1) >> 8) + ((pRgbf_ofs->g * r2) >> 8);
                pRgbf->b = ((pRgbf_ori->b * r1) >> 8) + ((pRgbf_ofs->b * r2) >> 8);
                pRgbf_ori++;
                pRgbf_ofs++;
                pRgbf++;
            } while (--vert_no > 0);
            pGroup_mod++;
            group_no++;
        } while (group_no < pParts->group_num);
    } else {
        // Register allocation only matches with the two pointer names swapped here.
        group_no = 0;
        do {
            pGroup = pParts->pGroup[group_no][wb_id];
            pRgbf_ori = pGroup->pRgbf;
            pRgbf = pGroup_mod->pRgbf;
            vert_no = pGroup->vert_num;
            do {
                *(QWORD *)pRgbf_ori = *(QWORD *)pRgbf;
                vert_no -= 4;
                pRgbf += 4;
                pRgbf_ori += 4;
            } while (vert_no > 0);
            pGroup_mod++;
            group_no++;
        } while (group_no < pParts->group_num);
    }
}

#endif
