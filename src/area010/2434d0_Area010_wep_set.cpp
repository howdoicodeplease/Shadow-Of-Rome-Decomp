#ifndef RECOVERED_C_AREA010_AREA010_WEP_SET_CPP
#define RECOVERED_C_AREA010_AREA010_WEP_SET_CPP

// Recovered from area010.cpp: Area010_wep_set at 0x2434d0, 136 bytes.
// Indexes the two weapon-id tables at 0x458e60 and 0x458e70 with
// `DAT_004be2e0 - base`, and for each non-0xff entry calls
// Pl_wep_set(0, slot, wep_id) with slot 0 (main) and 1 (sub).

extern short DAT_004be2e0;
extern unsigned char DAT_00458e60[];
extern unsigned char DAT_00458e70[];

extern void Pl_wep_set(unsigned char pl_no, unsigned char parts_no,
                       unsigned char wep_id);

void Area010_wep_set(unsigned short base)
{
    unsigned char wep_id = DAT_00458e60[DAT_004be2e0 - base];
    if (wep_id != 0xff)
        Pl_wep_set(0, 0, wep_id);
    wep_id = DAT_00458e70[DAT_004be2e0 - base];
    if (wep_id != 0xff)
        Pl_wep_set(0, 1, wep_id);
}

#endif
