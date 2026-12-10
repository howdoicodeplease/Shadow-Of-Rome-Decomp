// Recovered from wep_opt.cpp: Wp30_prog at 0x26e1d0, 1268 bytes.
// group3 clean C

#ifndef RECOVERED_WP30_PROG_CPP
#define RECOVERED_WP30_PROG_CPP

class HIT_WORK {
public:
    unsigned char m0;
    char pad0[0x60 - 1];
    void *m60;
    char pad1[0x68 - 0x64];
    unsigned short m68;
    char pad2[0x70 - 0x6a];
    unsigned long m70;
    unsigned long m78;
    char pad3[0x84 - 0x80];
    short m84;
};

class OFS_TBL {
public:
    float m0;
    float m4;
    float m8;
    float mC;
    char pad[0x18 - 0x10];
};

class classCHR;

class classOTHER {
public:
    char pad0[0x4e8];
    unsigned long m4e8;
};

class classCHR {
public:
    char pad0[0x20];
    unsigned long m20;
    char pad1[0x50 - 0x28];
    char m50[0x21c - 0x50];
    void *m21c;
    char pad2[0x448 - 0x220];
    unsigned int m448;
    char pad3[0x4d8 - 0x44c];
    short m4d8;
    char pad4[0x520 - 0x4da];
    classOTHER *m520;
    int m524;
};

class classWEAPON {
public:
    char pad0[2];
    unsigned char m2;
    char pad1[0x14 - 3];
    unsigned char m14;
    char pad1b;
    unsigned char m16;
    char pad2[0x20 - 0x17];
    unsigned long m20;
    unsigned long m28;
    char pad3[0x50 - 0x30];
    char m50[0x90 - 0x50];
    float m90[4];
    char pad4[0x384 - 0xa0];
    classCHR *m384;
    classWEAPON *m388;
    char pad5[0x394 - 0x38c];
    signed char m394;
    signed char m395;
    char pad6;
    signed char m397;
    signed char m398;
    char pad7[0x39c - 0x399];
    float m39c;
    float m3a0;
    float m3a4;
    short m3a8;
    short m3aa;
    short m3ac;
    char pad8[0x4b0 - 0x3ae];
    char m4b0[0x4e1 - 0x4b0];
    signed char m4e1;
    short m4e2;
    short m4e4;
    char pad9[0x510 - 0x4e6];
    OFS_TBL *m510;
};

extern "C" HIT_WORK *get_hit_work_adr__8classHITFi(void *, int);
extern "C" int Wep_offset_id_get__FUii(unsigned int, unsigned int);
extern "C" void jnt_parent_set_dir__15classMODEL_BASEFUcP15classMODEL_BASEScfffsss(void *, unsigned char, void *, signed char, float, float, float, short, short, short);
extern "C" unsigned int seq_get__18classMOTION_SPLINEFUi(void *, unsigned int);
extern "C" void Set_shield_burn__FP14classOBJ_MODELUc(void *, unsigned char);
extern "C" void Set_shield_oil__FP14classOBJ_MODELUc(void *, unsigned char);
extern "C" void Set_all_tbl_efc_pos__FUsUiPf(unsigned short, unsigned int, float *);

void Wp30_prog(classWEAPON *pWep)
{
    classCHR *pChr = pWep->m384;
    HIT_WORK *pHit;
    OFS_TBL *pOfs;

    if (pWep->m14 == 2) {
        return;
    }
    switch (pWep->m16) {
    case 0:
        get_hit_work_adr__8classHITFi(pWep->m4b0, 1)->m60 = pWep;
        pWep->m16++;
    case 1:
        pHit = get_hit_work_adr__8classHITFi(pWep->m4b0, 1);
        if (pHit != 0 && pHit->m0 != 0) {
            unsigned long attr = pHit->m78;
            if (attr & 0x200000) {
                if (!(pWep->m28 & 0x20000000000UL)) {
                    short n = pHit->m84;
                    if (pWep->m4e4 < n) {
                        pWep->m4e4 = n;
                    }
                } else {
                    if (pWep->m4e2 < pHit->m84 / 10) {
                        pWep->m4e2 = pHit->m84 / 10;
                    }
                }
            }
            if ((attr & 0xc4000) && !(pWep->m28 & 0x20000000000UL) &&
                (pWep->m28 & 0x40000000000UL)) {
                pWep->m4e2 = pWep->m4e4 / 10;
                pWep->m4e4 = 0;
            }
        }
        if (pWep->m397 == 2 && (pChr->m20 & 0x20000000000UL) &&
            (pWep->m28 & 0x40000000000UL)) {
            pWep->m4e2 = pWep->m4e4 / 10;
            pWep->m4e4 = 0;
            if (pWep->m4e2 < pChr->m4d8) {
                pWep->m4e2 = pChr->m4d8;
            }
        }
        if (pWep->m4e4 > 0) {
            pWep->m4e4--;
            pWep->m20 |= 0x40000000000UL;
            if (!(pWep->m28 & 0x40000000000UL)) {
                Set_shield_oil__FP14classOBJ_MODELUc(pWep, pWep->m2);
            }
        }
        if (pWep->m4e2 > 0) {
            pWep->m4e2--;
            pWep->m20 |= 0x20000000000UL;
            if (!(pWep->m28 & 0x20000000000UL)) {
                Set_shield_burn__FP14classOBJ_MODELUc(pWep, pWep->m2);
            }
        }
    }
    if (pWep->m397 == 2 && pWep->m395 == 3) {
        pOfs = &pWep->m510[Wep_offset_id_get__FUii(pChr->m448, 1)];
        if (pChr->m520 != 0 && (pChr->m520->m4e8 & 0x200000000000UL)) {
            pWep->m3a4 = pOfs->mC - 12.0f;
        } else if (pChr->m524 != 0) {
            pWep->m3a4 = pOfs->mC - 3.0f;
        } else {
            pWep->m3a4 = pOfs->mC;
        }
        jnt_parent_set_dir__15classMODEL_BASEFUcP15classMODEL_BASEScfffsss(
            pWep->m50, 0, pChr->m50, pWep->m394, pWep->m39c, pWep->m3a0,
            pWep->m3a4, pWep->m3a8, pWep->m3aa, pWep->m3ac);
    }
    if (pWep->m397 == 9) {
        if (pWep->m398 != 9) {
            get_hit_work_adr__8classHITFi(pWep->m4b0, 0)->m0 = 0;
            get_hit_work_adr__8classHITFi(pWep->m4b0, 1)->m0 = 0;
            Set_all_tbl_efc_pos__FUsUiPf(40, 1024, pWep->m90);
        }
    } else {
    if (pWep->m397 == 2 && (pChr->m20 & 0x40000000)) {
        if (seq_get__18classMOTION_SPLINEFUi(pChr->m21c, 0) & 0x40000000) {
            get_hit_work_adr__8classHITFi(pWep->m4b0, 0)->m0 = 1;
        } else {
            get_hit_work_adr__8classHITFi(pWep->m4b0, 0)->m0 = 0;
        }
    } else if (pWep->m4e1 == 0) {
        get_hit_work_adr__8classHITFi(pWep->m4b0, 0)->m0 = 0;
    } else {
        get_hit_work_adr__8classHITFi(pWep->m4b0, 0)->m0 = 1;
    }
    get_hit_work_adr__8classHITFi(pWep->m4b0, 1)->m0 = 1;
    if (pWep->m20 & 0x20000000000UL) {
        get_hit_work_adr__8classHITFi(pWep->m4b0, 1)->m68 = 1;
        get_hit_work_adr__8classHITFi(pWep->m4b0, 1)->m70 = 0x30000080000UL;
    } else {
        get_hit_work_adr__8classHITFi(pWep->m4b0, 1)->m68 = 0;
        get_hit_work_adr__8classHITFi(pWep->m4b0, 1)->m70 = 0;
    }
    pWep->m388 = pWep;
    }
}

#endif
