// Recovered from c_snddrv.cpp: sdt_extraction at 0x227210, 4660 bytes.
// big10 clean C

// classSNDDRV::sdt_extraction at 0x227210, 4660 bytes.
// Turns the queued SE requests (Se_entry_tbl) into voice-channel key-on
// packets: Flg&4 updates the channels already playing a request, otherwise
// the SDT chain is walked (random table, slot, voice-channel choice,
// priority stealing, random pitch/tune) and each split gets a BIND_DATA
// packet and a VCH_MANAGER record. Returns nonzero when a packet was made.
//
// Matching notes: the duplicate check and se_kill are inlines (the count
// is re-extended through `i`); `Voice_prio != 0` (not a bare test) avoids
// an extra andi; vol_calculator's last parameter is an int; `continue`
// targets must include the cnt0 decrement, so they are gotos.

#ifndef RECOVERED_SDT_EXTRACTION_CPP
#define RECOVERED_SDT_EXTRACTION_CPP

#include "include/vu0.h"

class AUTO_DELAY_WORK;
class RND_REQ_TBL;
class SDT_STRUCT;
class SEKILL_ENTRY;
class SEREQ_ENTRY;
class SE_GITR;
class SLOT_MANAGER;
class VCH_MANAGER;
class sceSifDmaData;

// class BIND_DATA, DWARF record 0xf35bf
class BIND_DATA {
public:
    unsigned int volume;
    char tune;
    char pitch;
    char pan;
    unsigned char slot;
    unsigned char id;
    unsigned char prog;
    unsigned char split;
    unsigned char monopoly;
    char etc;
    char data_flg;
    char data_flg2;
    char dummy[1];
};
// class RND_REQ_TBL, DWARF record 0x6dcaa6
class RND_REQ_TBL {
public:
    char req_no;
    char percentage;
};
// class RND_REQ, DWARF record 0x6dd4fe
class RND_REQ {
public:
    char id;
    char total;
    RND_REQ_TBL tbl[7];
};
// class SDT_STRUCT, DWARF record 0x51f96
class SDT_STRUCT {
public:
    unsigned char Mode;
    unsigned char dymmy0;
    unsigned char Slot_ID;
    unsigned char Priority;
    unsigned char Vch;
    unsigned char Ran_vol;
    unsigned char Pan;
    unsigned char dymmy1;
    unsigned char Dac_monopoly;
    unsigned char Dolby_Program;
    unsigned char Reverseflg_Sprit;
    unsigned char Ran_Tune;
    unsigned char Randam_no;
    unsigned char Ran_pitch;
    unsigned char Link_no;
    unsigned char Flanging;
};
// class SE_GITR, DWARF record 0x5dbe3
class SE_GITR {
public:
    unsigned char Group;
    unsigned char Id;
    unsigned char Type;
    unsigned char Req_no;
};
// class SEREQ_ENTRY, DWARF record 0x641c9
class SEREQ_ENTRY {
public:
    float Pro_pos[4];
    SE_GITR G_I_T_R;
    unsigned int Dis_id;
    unsigned int Flg;
    unsigned char Be_flg;
    unsigned char Slot_ID;
    signed char Par0;
    signed char Par1;
    unsigned int Par2;
    int com;
    unsigned int arg_1;
    unsigned int arg_2;
    unsigned int arg_3;
    unsigned int arg_4;
    unsigned int arg_5;
    unsigned int arg_6;
    SDT_STRUCT *pSdt;
    SLOT_MANAGER *pSlot;
    float In_range;
    unsigned char Voice_prio;
    unsigned char _pad1_3[3];
};
// class VCH_MANAGER, DWARF record 0x50350
class VCH_MANAGER {
public:
    float Pro_pos[4];
    SE_GITR G_I_T_R;
    unsigned int Dis_id;
    unsigned int Flg;
    unsigned char Slot_id;
    unsigned char Priority;
    unsigned char Status;
    unsigned char Key_on_flg;
    float Old_dist;
    float Old_diff;
    float In_range;
    signed char Prog;
    signed char Split;
    signed char Data_flg;
    signed char Data_flg2;
    signed char Monopoly;
    signed char Base_pitch;
    signed char Base_tune;
    signed char Add_pitch;
    signed char Add_tune;
    unsigned char Flanging_timer;
    unsigned char Vol_curb_index_no;
    unsigned char Voice_prio;
    unsigned char fade_max;
    unsigned char fade_cnt;
    unsigned char fade_add;
    unsigned char _pad2_5[5];
};
// class SLOT_MANAGER, DWARF record 0x41106
class SLOT_MANAGER {
public:
    unsigned int dummy0;
    unsigned int dummy1;
    unsigned int Sdt_local_addr;
    unsigned int Sdt_size;
    unsigned char *pData_sq_sdt;
    unsigned char *pData_hd;
    unsigned char *pData_bd;
    unsigned char Group;
    unsigned char Id;
    unsigned char Type;
    signed char Slot_id;
    unsigned char Divide_mode;
    unsigned char padd[3];
    unsigned int brock_num;
    unsigned int Hd_local_addr;
    unsigned int Hd_size;
    unsigned int Bd_local_addr;
    unsigned int Bd_size;
    unsigned int Aligned_size[4];
};
// class sceSifDmaData, DWARF record 0x5bbdd
class sceSifDmaData {
public:
    unsigned int data;
    unsigned int addr;
    unsigned int size;
    unsigned int mode;
};
// class SEKILL_ENTRY, DWARF record 0x4aa96
class SEKILL_ENTRY {
public:
    SE_GITR G_I_T_R;
    unsigned int Dis_id;
};
// class AUTO_DELAY_WORK, DWARF record 0x50765
class AUTO_DELAY_WORK {
public:
    unsigned int GITR;
    unsigned int Dis_id;
    unsigned int Mvol;
    unsigned char Data;
    unsigned char Index;
    unsigned char Vol;
    unsigned char Delay;
};
// class classSNDDRV, DWARF record 0x6112b
class classSNDDRV {
public:
    SLOT_MANAGER Slot[48];
    sceSifDmaData transData;
    SEREQ_ENTRY Se_entry_tbl[64];
    SEKILL_ENTRY Kill_entry_tbl[64];
    VCH_MANAGER Vch_status[48];
    AUTO_DELAY_WORK Auto_dealy[4];
    unsigned char *(mpSdt_adr[48]);
    void *(mpSeq_adr[4]);
    void *(mpHd_adr[48]);
    float (*mpLis_pos)[4];
    float (*mpLis_pos2)[4];
    float (*mpLis_pos3)[4];
    unsigned char mSE_master_vol;
    unsigned char mSQ_master_vol;
    unsigned char mCD_master_vol;
    unsigned char mOld_SE_master_vol;
    unsigned char mDop_flg;
    unsigned char mSe_entry_num;
    unsigned char mListening_mode;
    unsigned char mBack_voltbl_flg;
    signed char mOutput_mode;
    unsigned char mDivide_rno;
    unsigned char mFree_ID;
    unsigned char mKill_entry_num;
    unsigned char Dummy;
    unsigned char _pad3_3[3];
    unsigned int mN_free_block;
    unsigned int mSpu2_freebuff_addr;
    unsigned short mSe_obj_block;
    unsigned short mSe_obj_block_num;
    unsigned int mFree_Vch_core0;
    unsigned int mFree_Vch_core1;
    int mMax_dist;
    float mUnit_distance;
    unsigned int mTrans_tmp_addr;
    unsigned int mTrans_tmp_size;
    unsigned int mTrans_data_size;
    unsigned int mTrans_sendAddr;
    unsigned int mTrans_spu_buff;
    unsigned char *mpTrans_buff;
    signed char *mpVolume_curv;
    int *mSnd_com_ck;
    void *mpDrv_tmp;
    unsigned int mAttribute;
    int mTranss_slot_id;
    unsigned int mKeyoff_core0;
    unsigned int mKeyoff_core1;
    unsigned int Vch_status_flg0;
    unsigned int Vch_status_flg1;
    unsigned int tensou_rno;
    unsigned int did;
    unsigned int end_flg;
    unsigned int move_size;
    unsigned char _pad4_28[28];

    unsigned int sdt_extraction(void);
    void data_slot_ck(void);
    unsigned int search_vch_status(SEREQ_ENTRY *pSe_entry);
    unsigned int vol_calculator(float *snd_pos, VCH_MANAGER *pVm, unsigned int vol_mode,
                                unsigned char Pattern, unsigned char flg, int par);
    int search_free_vch(unsigned int core_mode);
    void auto_delay_entry(VCH_MANAGER *pVch_sta, unsigned int Mvol, unsigned int Data);
    void se_kill(unsigned int gitr, unsigned int dis_id);
};


float Fpu_distance(float *a, float *b);

struct SND_PACK {
    unsigned char _pad0[24];
    unsigned int keyon0;
    unsigned int keyon1;
    BIND_DATA data[48];
};

extern SND_PACK DAT_004c8cc0;
extern unsigned char DAT_00504c20[];
extern unsigned char DAT_00507ec4;
extern unsigned int DAT_004ec270;

inline unsigned char se_same_count(classSNDDRV *p, SEREQ_ENTRY *pSe)
{
    VCH_MANAGER *pVm;
    unsigned int j;
    unsigned int gitr;
    unsigned char n;

    gitr = *(unsigned int *)&pSe->G_I_T_R;
    n = 0;
    pVm = p->Vch_status;
    j = 0;
    do {
        if (gitr == *(unsigned int *)&pVm->G_I_T_R) {
            if (pVm->Flanging_timer == 255) n++;
            if (pVm->Flanging_timer) n++;
        }
        j++;
        pVm++;
    } while (j < 48);
    return n;
}

inline void classSNDDRV::se_kill(unsigned int gitr, unsigned int dis_id)
{
    if (mKill_entry_num < 64) {
        SEKILL_ENTRY *pKill = &Kill_entry_tbl[mKill_entry_num];
        *(unsigned int *)&pKill->G_I_T_R = gitr;
        pKill->Dis_id = dis_id;
        mKill_entry_num++;
    }
}

unsigned int classSNDDRV::sdt_extraction(void)
{
    SDT_STRUCT *pSdt;
    SEREQ_ENTRY *pSe_entry;
    BIND_DATA *pPack;
    RND_REQ rnd_data;
    int indexNo;
    int link_loop;
    int se_obj_flg;
    unsigned int req_flg;
    unsigned int cnt0;
    unsigned int cnt1;
    unsigned int rand;
    int slot_id;
    int Vch;
    int Data_Vch;
    int Data_flg;
    int Priority;
    unsigned int monopoly;
    int rnd_width;
    signed char rnd_pitchp;
    signed char rnd_tunep;
    signed char actTune;
    signed char actPitch;
    unsigned char i;
    unsigned char pri_min;
    unsigned char vch_no;

    req_flg = 0;
    data_slot_ck();
    pSe_entry = Se_entry_tbl;
    cnt0 = mSe_entry_num;
    do {
        if (pSe_entry->Be_flg) {
            if (pSe_entry->Flg & 4) {
                pSe_entry->Be_flg = 0;
                if ((cnt1 = search_vch_status(pSe_entry)) != 0) {
                    do {
                        cnt1--;
                        Vch = DAT_00504c20[cnt1];
                        if (Vch < 48 && Vch != 255) {
                            pPack = &DAT_004c8cc0.data[Vch];
                            if (Vch_status[Vch].Flg & 1) {
                                pPack->volume = mSE_master_vol;
                            } else if (Vch_status[Vch].In_range == 1.0f) {
                                pPack->volume = vol_calculator(pSe_entry->Pro_pos, &Vch_status[Vch], 0,
                                                               Vch_status[Vch].Vol_curb_index_no,
                                                               pSe_entry->Flg, pSe_entry->Par0);
                            } else if (Fpu_distance(*mpLis_pos, pSe_entry->Pro_pos) <= Vch_status[Vch].In_range) {
                                pPack->volume = vol_calculator(pSe_entry->Pro_pos, &Vch_status[Vch], 0,
                                                               Vch_status[Vch].Vol_curb_index_no,
                                                               pSe_entry->Flg, pSe_entry->Par0);
                            } else {
                                pPack->volume = 0;
                            }
                            if (!DAT_00507ec4) pPack->volume = 0;
                            if (mAttribute & 1) pPack->volume = 0;
                            pPack->etc = 0;
                            pPack->pitch = Vch_status[Vch].Base_pitch + Vch_status[Vch].Add_pitch;
                            pPack->tune = Vch_status[Vch].Base_tune + Vch_status[Vch].Add_tune;
                            pPack->slot = Vch;
                            pPack->id = Vch_status[Vch].Slot_id;
                            pPack->prog = Vch_status[Vch].Prog;
                            pPack->split = Vch_status[Vch].Split;
                            pPack->monopoly = Vch_status[Vch].Monopoly;
                            pPack->data_flg = Vch_status[Vch].Data_flg;
                            pPack->data_flg2 = Vch_status[Vch].Data_flg2;
                            Vu0CopyVector(Vch_status[Vch].Pro_pos, pSe_entry->Pro_pos);
                            req_flg++;
                        }
                    } while (cnt1);
                }
                goto next_entry;
            }
            pSe_entry->Be_flg = 0;
            indexNo = pSe_entry->G_I_T_R.Req_no;
            pSdt = &pSe_entry->pSdt[indexNo];
            if (!pSdt) goto next_entry;
            if (!(pSe_entry->Flg & 0x200)) {
                i = se_same_count(this, pSe_entry);
                if (i) goto next_entry;
            }
            se_obj_flg = 0;
            link_loop = 1;
            do {
                if (pSdt->Mode != 1) break;
                if (pSdt->Randam_no) {
                    rnd_data = *(RND_REQ *)&pSe_entry->pSdt[pSdt->Randam_no];
                    rnd_data.total = 0;
                    rand = DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5;
                    rand >>= 5;
                    rand %= 100;
                    cnt1 = 0;
                    do {
                        rnd_data.total += rnd_data.tbl[cnt1].percentage * 10;
                        if (rand < rnd_data.total) {
                            if (rnd_data.tbl[cnt1].req_no != indexNo) {
                                pSdt = &pSe_entry->pSdt[rnd_data.tbl[cnt1].req_no];
                            }
                            break;
                        }
                        cnt1++;
                    } while (cnt1 < 7);
                }
                slot_id = pSe_entry->Slot_ID;
                if (slot_id == 255) {
                    slot_id = pSdt->Slot_ID;
                } else if (slot_id >= 7 && pSe_entry->G_I_T_R.Req_no != 8) {
                    se_obj_flg = 1;
                }
                if ((pSe_entry->arg_1 & 0x20000000) == 0x20000000 &&
                    (pSe_entry->arg_1 & 0x1000000) == 0x1000000) {
                    Vch += (unsigned char)(pSe_entry->arg_2 >> 24);
                    if (Vch >= 48) goto link_next;
                    if (Vch < 0) goto link_next;
                    se_obj_flg = 0;
                } else {
                    if (pSdt->Dac_monopoly & 8) {
                        Vch = search_free_vch((pSdt->Vch >> 5) & 3);
                        if (Vch > 47) {
                            Vch = 47;
                        } else if (Vch < 7) {
                            Vch = 8;
                        }
                    } else {
                        Vch = pSdt->Vch & 0x1f;
                        if (pSdt->Vch & 0x20) Vch += 24;
                        if (Vch >= 48) goto link_next;
                        if (Vch < 0) goto link_next;
                        se_obj_flg = 0;
                    }
                    if ((pSe_entry->arg_1 & 0x20000000) == 0x20000000 &&
                        (pSe_entry->arg_1 & 0x2000000) == 0x2000000) {
                        Vch += (unsigned char)(pSe_entry->arg_2 >> 24);
                        if (Vch > 47) {
                            Vch = 47;
                        } else if (Vch < 0) {
                            Vch = 0;
                        }
                    }
                }
                if (pSe_entry->Flg & 0x200) {
                    Vch += pSe_entry->Par0;
                    if (Vch >= 48) goto link_next;
                    if (Vch < 0) Vch = 0;
                }
                Priority = pSdt->Priority & 0x7f;
                cnt1 = 0;
                if (se_obj_flg == 1) {
                    do {
                        if (Vch + cnt1 * mSe_obj_block >= 48) goto link_next;
                        if (!Vch_status[Vch + cnt1 * mSe_obj_block].Key_on_flg) break;
                        cnt1++;
                    } while (cnt1 < mSe_obj_block_num);
                    if (cnt1 >= mSe_obj_block_num) {
                        cnt1 = 0;
                        do {
                            if (Vch + cnt1 * mSe_obj_block >= 48) goto link_next;
                            if (Vch_status[Vch + cnt1 * mSe_obj_block].Priority < Priority) break;
                            cnt1++;
                        } while (cnt1 < mSe_obj_block_num);
                        if (cnt1 >= mSe_obj_block_num) {
                            cnt1 = 0;
                            do {
                                if (Vch + cnt1 * mSe_obj_block >= 48) goto link_next;
                                if (Vch_status[Vch + cnt1 * mSe_obj_block].Priority == Priority) {
                                    if (pSdt->Priority & 0x80) break;
                                }
                                cnt1++;
                            } while (cnt1 < mSe_obj_block_num);
                            if (cnt1 >= mSe_obj_block_num) goto link_next;
                        }
                    }
                    if (cnt1 >= mSe_obj_block_num) {
                        pri_min = 127;
                        cnt1 = 0;
                        do {
                            if (Vch + cnt1 * mSe_obj_block >= 48) goto link_next;
                            if (Vch_status[Vch + cnt1 * mSe_obj_block].Priority < pri_min) {
                                vch_no = Vch + cnt1 * mSe_obj_block;
                                pri_min = Vch_status[vch_no].Priority;
                            }
                            cnt1++;
                        } while (cnt1 < mSe_obj_block_num);
                        Vch = vch_no;
                    } else {
                        Vch += cnt1 * mSe_obj_block;
                        if (Vch > 47) goto link_next;
                    }
                } else {
                    if (Vch_status[Vch].Key_on_flg == 1) {
                        if (Vch_status[Vch].Priority > Priority) goto link_next;
                        if (Vch_status[Vch].Priority == Priority) {
                            if (!(pSdt->Priority & 0x80)) goto link_next;
                        }
                    }
                }
                monopoly = (pSdt->Dac_monopoly & 7) + 1;
                rnd_pitchp = pSdt->Ran_pitch >> 4;
                rnd_tunep = pSdt->Ran_Tune >> 4;
                cnt1 = 0;
                do {
                    if (pSdt->Ran_pitch || pSdt->Ran_Tune) {
                        rnd_width = rnd_pitchp + (pSdt->Ran_pitch & 0xf) + 1;
                        rand = DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5;
                        rand %= rnd_width;
                        if (rand < rnd_pitchp + 1) {
                            actPitch += (signed char)(rnd_pitchp - rand);
                            if (rand == 0) {
                                if (rnd_tunep) {
                                    rand = DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5;
                                    rand %= rnd_tunep + 1;
                                    actTune = rand * 10;
                                } else {
                                    actTune = 0;
                                }
                            } else {
                                rand = DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5;
                                rand %= 10;
                                actTune = rand * 10;
                            }
                        } else {
                            if (rnd_pitchp < rand) {
                                actPitch -= (signed char)(rand - rnd_pitchp);
                            }
                            if (rand == rnd_width - 1) {
                                if (rnd_tunep) {
                                    rand = DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5;
                                    rand %= (pSdt->Ran_Tune & 0xf) + 1;
                                    actTune = rand * 10;
                                } else {
                                    actTune = 0;
                                }
                            } else {
                                rand = DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5;
                                rand %= 10;
                                actTune = rand * 10;
                            }
                        }
                    } else {
                        actPitch = 0;
                        actTune = 0;
                    }
                    if (pSe_entry->Flg & 2) {
                        actPitch = pSe_entry->Par0;
                    }
                    if (Vch + cnt1 >= 48) goto link_next;
                    Vch_status[Vch + cnt1].Key_on_flg = 1;
                    Vch_status[Vch + cnt1].Priority = Priority & 0x7f;
                    if (pSe_entry->arg_1 & 0x80000000) {
                        if (Vch + cnt1 >= 24) {
                            Data_Vch = Vch + cnt1 - 24;
                            pSe_entry->arg_6 |= 1 << Data_Vch;
                            Data_Vch += 24;
                        } else {
                            Data_Vch = Vch + cnt1;
                            if (Data_Vch > 23) {
                                Data_Vch = Vch + cnt1 - 24;
                                pSe_entry->arg_6 |= 1 << Data_Vch;
                                Data_Vch += 24;
                            } else {
                                pSe_entry->arg_5 |= 1 << (Vch + cnt1);
                            }
                        }
                    }
                    if (Data_Vch >= 48) goto link_next;
                    if (Data_Vch < 0) goto link_next;
                    pPack = &DAT_004c8cc0.data[Data_Vch];
                    if (Vch + cnt1 >= 48) goto link_next;
                    if (pSe_entry->Flg & 8) {
                        pPack->volume = 0;
                    } else if (pSe_entry->Flg & 1) {
                        if (pSdt->Pan & 0x80) {
                            pSe_entry->arg_1 |= 0x10000;
                            pPack->volume = mSE_master_vol;
                            pPack->pan = pSdt->Pan;
                        } else if (pSe_entry->arg_1 & 0x30000) {
                            pPack->volume = mSE_master_vol;
                            pPack->pan = 0;
                        } else {
                            pSe_entry->arg_1 |= 0x10000;
                            pPack->volume = mSE_master_vol;
                            pPack->pan = 0;
                        }
                    } else {
                        if (Vch + cnt1 >= 48) goto link_next;
                        if (pSdt->Dolby_Program & 0x80) {
                            Vch_status[Vch + cnt1].Pro_pos[0] = pSe_entry->Pro_pos[0];
                            Vch_status[Vch + cnt1].Pro_pos[1] = pSe_entry->Pro_pos[1];
                            Vch_status[Vch + cnt1].Pro_pos[2] = pSe_entry->Pro_pos[2];
                            Vch_status[Vch + cnt1].Pro_pos[3] = pSe_entry->Pro_pos[3];
                            Vch_status[Vch + cnt1].Old_dist = 0;
                            Vch_status[Vch + cnt1].Old_diff = 0;
                            pPack->volume = vol_calculator(pSe_entry->Pro_pos, &Vch_status[Vch + cnt1], 0,
                                                           pSdt->Dac_monopoly >> 4,
                                                           pSe_entry->Flg, pSe_entry->Par0);
                        } else if (pSdt->Pan & 0x80) {
                            pSe_entry->arg_1 |= 0x10000;
                            pPack->volume = mSE_master_vol;
                            pPack->pan = pSdt->Pan;
                        } else if (pSe_entry->arg_1 & 0x30000) {
                            pPack->volume = mSE_master_vol;
                            pPack->pan = 0;
                        } else {
                            pSe_entry->arg_1 |= 0x10000;
                            pPack->volume = mSE_master_vol;
                            pPack->pan = 0;
                        }
                    }
                    if (pSe_entry->arg_1 & 0x600000) {
                        pPack->pitch = (unsigned char)pSe_entry->arg_4 + Vch_status[Vch + cnt1].Add_pitch;
                        pPack->tune = Vch_status[Vch + cnt1].Add_tune;
                        Vch_status[Vch + cnt1].Base_pitch = actPitch;
                        Vch_status[Vch + cnt1].Base_tune = actTune;
                    } else {
                        pPack->pitch = actPitch + Vch_status[Vch + cnt1].Add_pitch;
                        pPack->tune = actTune + Vch_status[Vch + cnt1].Add_tune;
                        Vch_status[Vch + cnt1].Base_pitch = actPitch;
                        Vch_status[Vch + cnt1].Base_tune = actTune;
                    }
                    pPack->slot = Vch + cnt1;
                    pPack->id = slot_id;
                    pPack->prog = pSdt->Dolby_Program & 0x7f;
                    pPack->split = pSdt->Reverseflg_Sprit & 0x7f;
                    Data_flg = (pSe_entry->arg_1 >> 17) & 0x2e;
                    if (pSe_entry->arg_1 & 0x20000000) Data_flg |= 1;
                    if (pSe_entry->Flg & 1) {
                        if (pSe_entry->arg_1 & 0x10000) Data_flg |= 0x40;
                        if (pSe_entry->arg_1 & 0x20000) Data_flg |= 0x80;
                        pPack->data_flg2 = 0;
                    } else {
                        pPack->data_flg2 = 1;
                    }
                    pPack->etc = 0;
                    if (pSe_entry->Flg & 0x40) {
                        Data_flg |= 5;
                        pPack->etc = pSe_entry->Par0;
                    }
                    if (pSe_entry->Flg & 0x80) {
                        Data_flg |= 9;
                        pPack->etc = pSe_entry->Par0;
                    }
                    if (pSe_entry->Flg & 0x20) {
                        Data_flg |= 3;
                        pPack->etc = pSe_entry->Par0;
                    }
                    if (!DAT_00507ec4) pPack->volume = 0;
                    if (pSe_entry->Voice_prio) {
                        for (i = 0; i < 48; i++) {
                            if (Vch_status[i].Voice_prio != 0) {
                                if (pSe_entry->Dis_id == Vch_status[i].Dis_id) {
                                    if (Vch_status[i].Voice_prio >= pSe_entry->Voice_prio) goto link_next;
                                    se_kill(*(unsigned int *)&Vch_status[i].G_I_T_R, Vch_status[i].Dis_id);
                                }
                            }
                        }
                    }
                    pPack->monopoly = cnt1;
                    pPack->data_flg = Data_flg;
                    DAT_004c8cc0.keyon0 |= pSe_entry->arg_5 & 0xffffff;
                    DAT_004c8cc0.keyon1 |= pSe_entry->arg_6 & 0xffffff;
                    Vu0CopyVectorMoveI(Vch_status[Vch + cnt1].Pro_pos, pSe_entry->Pro_pos);
                    Vch_status[Vch + cnt1].G_I_T_R = pSe_entry->G_I_T_R;
                    Vch_status[Vch + cnt1].Dis_id = pSe_entry->Dis_id;
                    Vch_status[Vch + cnt1].Flg = pSe_entry->Flg;
                    Vch_status[Vch + cnt1].Slot_id = slot_id;
                    Vch_status[Vch + cnt1].Prog = pPack->prog;
                    Vch_status[Vch + cnt1].Split = pPack->split;
                    Vch_status[Vch + cnt1].Monopoly = pPack->monopoly;
                    Vch_status[Vch + cnt1].Data_flg = Data_flg;
                    Vch_status[Vch + cnt1].Data_flg2 = pPack->data_flg2;
                    Vch_status[Vch + cnt1].In_range = pSe_entry->In_range;
                    Vch_status[Vch + cnt1].Flanging_timer = pSdt->Flanging;
                    Vch_status[Vch + cnt1].Voice_prio = pSe_entry->Voice_prio;
                    Vch_status[Vch + cnt1].Vol_curb_index_no = (unsigned char)pSdt->Dac_monopoly >> 4;
                    if (pSe_entry->Flg & 0x10) {
                        req_flg = (pPack->volume >> 16) & 0xffff;
                        pPack->volume &= 0xffff;
                        req_flg = req_flg * 70 / 100;
                        pPack->volume = pPack->volume * 70 / 100;
                        pPack->volume = (req_flg << 16) | (pPack->volume & 0xffff);
                        auto_delay_entry(&Vch_status[Vch + cnt1], pPack->volume, pSe_entry->Par0);
                    }
                    if ((mAttribute & 0x11) == 1) {
                        pPack->volume = 0;
                    }
                    if ((mAttribute & 0x11) == 0x11) {
                        pPack->volume = 0;
                        pPack->data_flg2 = 1;
                    }
                    if (!DAT_00507ec4) {
                        pPack->volume = 0;
                        pPack->data_flg2 = 1;
                    }
                    req_flg = 1;
                    cnt1++; if (Vch == 23) break;
                    if (Vch + cnt1 >= 48) break;
                } while (cnt1 < monopoly);
            link_next:
                if (pSdt->Link_no == 255) {
                    link_loop = 0;
                } else {
                    pSdt = &pSe_entry->pSdt[pSdt->Link_no];
                }
            } while (link_loop);
        }
    next_entry:
        cnt0--;
        pSe_entry++;
    } while (cnt0);
    return req_flg;
}

#endif
