// Recovered from c_model_base.cpp: Mod_mapping at 0x222920, 536 bytes.
// group2 (from group3's park): pData = mpData; pData[i] = (char*)pMod + pData[i]

#ifndef RECOVERED_MOD_MAPPING_CPP
#define RECOVERED_MOD_MAPPING_CPP

struct MOD_GROUP_TBL {
    unsigned int m0;               // +0x0
    unsigned int mp4;              // +0x4
    unsigned int mp8;              // +0x8
    unsigned int mpC;              // +0xc
    unsigned int mp10;             // +0x10
    unsigned int mp14;             // +0x14
    unsigned int mp18;             // +0x18
};

struct MOD_SCR_GROUP_TBL {
    unsigned int m0;
    unsigned int mp4;
    unsigned int mp8;
    unsigned int mpC;
    unsigned int mp10;             // +0x10
    unsigned int mpData;           // +0x14
    unsigned int mp18;
};

struct MOD_OBJ_GROUP_TBL {
    unsigned int m0;
    unsigned int mp4;
    unsigned int mp8;
    unsigned int mpC;
    unsigned int mp10;             // +0x10
    unsigned int mp14;             // +0x14
    unsigned int mp18;
};

struct MOD_PARTS_TBL {
    unsigned char _pad_0[0x1a];
    unsigned char mFormat_type;    // +0x1a
    unsigned char _pad_1b[0x20 - 0x1b];
    unsigned int mpGroup_tbl;      // +0x20
    unsigned char mGroup_num;      // +0x24
    unsigned char _pad_25[0x30 - 0x25];
    unsigned int mp30;             // +0x30
    unsigned char _pad_34[0x39 - 0x34];
    unsigned char mShape_num;      // +0x39
    unsigned char _pad_3a[80 - 0x3a];
};

struct MOD_ENV {
    unsigned char _pad_0[8];
    unsigned int mp8;              // +0x8
    unsigned char _pad_c[0x20 - 0xc];
    unsigned int mp20;             // +0x20
};

struct MOD_HEAD {
    unsigned short mParts_num;     // +0x0
    unsigned char _pad_2[3];
    unsigned char mFlag;           // +0x5
    unsigned char _pad_6[2];
    unsigned int mpEnv;            // +0x8
    unsigned int mpC;              // +0xc
};

void Mod_mapping(MOD_HEAD *pMod)
{
    MOD_PARTS_TBL *pParts_tbl;
    MOD_PARTS_TBL *pParts_tbl_end;
    MOD_GROUP_TBL *pGroup_tbl;
    unsigned int format_type;
    unsigned int group_num;
    unsigned int shape_num;
    unsigned int i;
    unsigned int j;
    unsigned int *pData;
    MOD_SCR_GROUP_TBL *pGroup;

    pParts_tbl = (MOD_PARTS_TBL *)(pMod + 1);
    pParts_tbl_end = pParts_tbl + pMod->mParts_num;
    format_type = pParts_tbl->mFormat_type;
    if (pMod->mFlag & 0x80) {
        return;
    }
    pMod->mFlag |= 0x80;
    if (pMod->mpC) {
        pMod->mpC += (unsigned int)pMod;
    }
    if (pMod->mpEnv >= 255) {
        pMod->mpEnv += (unsigned int)pMod;
        if (format_type == 1) {
            ((MOD_ENV *)pMod->mpEnv)->mp8 += (unsigned int)pMod;
        }
        if (format_type == 0) {
            ((MOD_ENV *)pMod->mpEnv)->mp20 += (unsigned int)pMod;
        }
    }
    do {
        if (pParts_tbl->mp30) {
            pParts_tbl->mp30 += (unsigned int)pMod;
        }
        pParts_tbl->mpGroup_tbl += (unsigned int)pMod;
        group_num = pParts_tbl->mGroup_num;
        pGroup_tbl = (MOD_GROUP_TBL *)pParts_tbl->mpGroup_tbl;
        switch (format_type) {
        case 1:
        if ((shape_num = pParts_tbl->mShape_num) != 0) {
            pGroup = (MOD_SCR_GROUP_TBL *)pGroup_tbl;
            j = 0;
            do {
                pGroup->mpData += (unsigned int)pMod;
                j++;
                pGroup++;
            } while (j < group_num);
            i = 0;
            do {
                pGroup = (MOD_SCR_GROUP_TBL *)pGroup_tbl;
                j = 0;
                do {
                    pData = (unsigned int *)pGroup->mpData;
                    j++;
                    pGroup++;
                    pData[i] = (unsigned int)((char *)pMod + pData[i]);
                } while (j < group_num);
                i++;
            } while (i < pParts_tbl->mShape_num);
        }
        }
        do {
            pGroup_tbl->mp4 += (unsigned int)pMod;
            pGroup_tbl->mp8 += (unsigned int)pMod;
            pGroup_tbl->mpC += (unsigned int)pMod;
            if (pGroup_tbl->mp18) {
                pGroup_tbl->mp18 += (unsigned int)pMod;
                pData = (unsigned int *)pGroup_tbl->mp18;
                shape_num = pData[-2];
                do {
                    *pData += (unsigned int)pMod;
                    pData++;
                } while (--shape_num);
            }
            switch (format_type) {
            case 0: {
                MOD_OBJ_GROUP_TBL *pGroup_obj = (MOD_OBJ_GROUP_TBL *)pGroup_tbl;
                pGroup_obj->mp10 += (unsigned int)pMod;
                pGroup_obj->mp14 += (unsigned int)pMod;
                pGroup_tbl++;
                break;
            }
            case 1: {
                MOD_SCR_GROUP_TBL *pGroup_scr = (MOD_SCR_GROUP_TBL *)pGroup_tbl;
                pGroup_scr->mp10 += (unsigned int)pMod;
                pGroup_tbl++;
                break;
            }
            }
        } while (--group_num);
        pParts_tbl++;
    } while (pParts_tbl < pParts_tbl_end);
}

#endif
