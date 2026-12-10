// Recovered from c_model.cpp: Model_need_work_size at 0x14e340, 2336 bytes.
// Model_need_work_size; pointer-walking parts loops, typed OBJ/SCR group tables, (Num+23)/24*144

// Recovered from c_model.cpp: Model_need_work_size at 0x14e340, 2336 bytes.
// Computes the work-buffer size for a model header, including the per-part
// group tables and the two (double-buffered) work areas.
// 

#ifndef RECOVERED_MODEL_NEED_WORK_SIZE_CPP
#define RECOVERED_MODEL_NEED_WORK_SIZE_CPP

struct SPHERE {
    float X;                        // +0x00
    float Y;                        // +0x04
    float Z;                        // +0x08
    float R;                        // +0x0c
};

struct MOD_GROUP_TBL;

struct MOD_SHAPE {
    float Vx;                       // +0x00
    float Vy;                       // +0x04
    float Vz;                       // +0x08
};

struct MOD_TM_SEQ {
    short Add_u;                    // +0x00
    short Add_v;                    // +0x02
    unsigned short Wait;            // +0x04
    unsigned char Command;          // +0x06
    unsigned char Data;             // +0x07
};

struct MOD_GROUP_TBL {
    unsigned short Num;             // +0x00
    unsigned char Tex_no;           // +0x02
    unsigned char Clut_ofs;         // +0x03
    void *pVert;                    // +0x04
    void *pNorm;                    // +0x08
    void *pTex;                     // +0x0c
    void *pMat;                     // +0x10
    void *pMat_w;                   // +0x14
    MOD_SHAPE **ppShape;            // +0x18
};

struct MOD_PARTS_TBL {
    SPHERE Culling_sphere;          // +0x00
    unsigned char Culling_bitmap[8]; // +0x10
    unsigned char Unit_bit;         // +0x18
    unsigned char Jnt_no;           // +0x19
    unsigned char Format_type;      // +0x1a
    unsigned char Vu_type;          // +0x1b
    unsigned int Status;            // +0x1c
    MOD_GROUP_TBL *pGroup_tbl;      // +0x20
    unsigned char Group_num;        // +0x24
    unsigned char Specular_type;    // +0x25
    unsigned short Alpha_rate;      // +0x26
    unsigned char Cc_tex_no;        // +0x28
    unsigned char Cc_start_no;      // +0x29
    unsigned short Cc_wait;         // +0x2a
    short Mt_k;                     // +0x2c
    unsigned short Mt_num;          // +0x2e
    MOD_TM_SEQ *pTm_seq;            // +0x30
    unsigned char Tm_num;           // +0x34
    unsigned char Tm_tex_no;        // +0x35
    unsigned char Pbc_r;            // +0x36
    unsigned char Pbc_g;            // +0x37
    unsigned char Pbc_b;            // +0x38
    unsigned char Color_offset_num; // +0x39
    unsigned char Glow_id;          // +0x3a
    unsigned char Pb_alpha;         // +0x3b
    unsigned int Kind_bit;          // +0x3c
    unsigned int Type_bit;          // +0x40
    unsigned int Specular_rgba;     // +0x44
    unsigned int Unique_id;         // +0x48
    unsigned int Poly_num;          // +0x4c
};

struct MOD_HEAD {
    unsigned short Parts_num;       // +0x00
    unsigned short Jnt_num;         // +0x02
    unsigned char Tex_num;          // +0x04
    unsigned char Status;           // +0x05
    unsigned char Format_ver;       // +0x06
    unsigned char dummy;            // +0x07
    void *pDisp_head;               // +0x08
    void *pOfs_head;                // +0x0c
    MOD_PARTS_TBL Parts_tbl[1];     // +0x10
};

struct MOD_OBJ_GROUP_TBL {
    unsigned short Num;
    unsigned char pad[26];
};

struct MOD_SCR_GROUP_TBL {
    unsigned short Num;
    unsigned char pad[26];
};

extern "C" void Mod_mapping(MOD_HEAD *);

int Model_need_work_size(MOD_HEAD * pMod, unsigned int attr)
{
    MOD_PARTS_TBL * pParts_tbl;
    MOD_OBJ_GROUP_TBL * pObj_group_tbl;
    MOD_SCR_GROUP_TBL * pScr_group_tbl;
    unsigned int * pOfs;
    int i;
    int j;
    int k;
    int size;
    int wb_id;
    int dup_flg;
    int mod_type;
    int jnt_num;
    int parts_num;
    int group_num;
    int entry_num;
    int vert_num;
    MOD_SHAPE ** ppShape;
    unsigned int unit_num;
    MOD_GROUP_TBL * pGroup_tbl;

    Mod_mapping(pMod);

    mod_type = pMod->Parts_tbl[0].Format_type;
    parts_num = pMod->Parts_num;
    size = 0;

    switch (mod_type) {
    case 0:
        pOfs = (unsigned int *)pMod->pOfs_head;
        if (pOfs != 0 && (attr & 0x2000) == 0) {
            jnt_num = pOfs[3];
        } else {
            jnt_num = 1;
        }
        size += jnt_num * 64;
        size += jnt_num * 224;
        size += parts_num * 384 + 32;
        for (i = 0; i < parts_num; i++) {
            ppShape = pMod->Parts_tbl[i].pGroup_tbl->ppShape;
            if (ppShape != 0) {
                size += ((int *)ppShape)[-2] * 4;
            }
        }
        size = (size + 15) & ~15;
        break;
    case 1:
        size += parts_num * 384 + 32;
        break;
    }

    pParts_tbl = pMod->Parts_tbl;
    for (i = 0; i < parts_num; i++, pParts_tbl++) {
        size += pParts_tbl->Group_num * 8;
    }

    if (mod_type == 0) {
        size = (size + 15) & ~15;
    }

    pParts_tbl = pMod->Parts_tbl;
    for (i = 0; i < parts_num; i++, pParts_tbl++) {
        group_num = pParts_tbl->Group_num;
        size += group_num * 4;
        size = (size + 15) & ~15;
        switch (mod_type) {
        case 0:
            size += group_num * 48;
            break;
        case 1:
            size += group_num * 64;
            break;
        }
        if (pParts_tbl->Status & 0x4000) {
            size += group_num * 4;
            size = (size + 15) & ~15;
            size += group_num * 224;
            size += group_num * 4;
            size = (size + 15) & ~15;
            size += group_num * 224;
        }
    }

    if (mod_type == 1) {
        unit_num = 0;
        for (i = 0; i < parts_num; i++) {
            j = pMod->Parts_tbl[i].Unit_bit;
            for (k = 0; j != 0; k++) {
                j >>= 1;
            }
            if (unit_num < (unsigned int)k) {
                unit_num = k;
            }
        }
        size += unit_num * 192;
    }

    pParts_tbl = pMod->Parts_tbl;
    for (i = 0; i < parts_num; i++, pParts_tbl++) {
        pGroup_tbl = pParts_tbl->pGroup_tbl;
        group_num = pParts_tbl->Group_num;
        dup_flg = 0;
        if (pGroup_tbl->ppShape != 0) {
            dup_flg = 1;
            size += group_num * 28;
            size += group_num * 28;
            size = (size + 15) & ~15;
            for (j = 0; j < group_num; j++, pGroup_tbl++) {
                vert_num = pGroup_tbl->Num;
                for (k = 0; k < 4; k++) {
                    size += vert_num * 12;
                    size = (size + 15) & ~15;
                }
            }
        }
        if (pParts_tbl->Status & 0x80) {
            if (dup_flg == 0) {
                size += group_num * 56;
                size = (size + 15) & ~15;
            }
            size += group_num * 8;
            size = (size + 15) & ~15;
        }
    }

    size = (size + 15) & ~15;

    switch (mod_type) {
    case 0:
        for (wb_id = 0; wb_id < 2; wb_id++) {
            size += 48;
            size += jnt_num * 64 + 176;
            size += parts_num * 32;
            size += parts_num * 16;
            size += parts_num * 48;
            pParts_tbl = pMod->Parts_tbl;
            for (i = 0; i < parts_num; i++, pParts_tbl++) {
                group_num = pParts_tbl->Group_num;
                pObj_group_tbl = (MOD_OBJ_GROUP_TBL *)pParts_tbl->pGroup_tbl;
                for (j = 0; j < group_num; j++, pObj_group_tbl++) {
                    size += ((pObj_group_tbl->Num + 23) / 24) * 144;
                }
                size += group_num * 16;
                if (pParts_tbl->Status & 0x4000) {
                    size += group_num * 16;
                }
            }
            size += 16;
        }
        break;
    case 1:
        for (wb_id = 0; wb_id < 2; wb_id++) {
            size += 224;
            size += parts_num * 32;
            size += parts_num * 16;
            size += parts_num * 48;
            pParts_tbl = pMod->Parts_tbl;
            for (i = 0; i < parts_num; i++, pParts_tbl++) {
                group_num = pParts_tbl->Group_num;
                pScr_group_tbl = (MOD_SCR_GROUP_TBL *)pParts_tbl->pGroup_tbl;
                for (j = 0; j < group_num; j++, pScr_group_tbl++) {
                    size += ((pScr_group_tbl->Num + 19) / 20) * 128;
                }
                size += group_num * 16;
            }
            size += 16;
        }
        break;
    }
    return size;
}

#endif
