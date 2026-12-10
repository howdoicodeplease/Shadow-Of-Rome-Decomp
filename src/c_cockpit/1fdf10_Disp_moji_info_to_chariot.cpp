// Recovered from c_cockpit.cpp: Disp_moji_info_to_chariot at 0x1fdf10, 196 bytes.
// OpenCode recovery, verified and registered by group 1

// Recovered from c_cockpit.cpp: Disp_moji_info_to_chariot at 0x1fdf10, 196 bytes.
// Draws the chariot moji info: case 8 uses the 0xcc position, all others 0x100.
// Verified byte-exact (0 words, 196/196 bytes) 2026-12-05. Not registered.
// Build: --rodata 0x49eb20; defsyms DAT_005039b8=0x5039b8, spr_gp_disp=0x334c00.

#ifndef RECOVERED_DISP_MOJI_INFO_TO_CHARIOT_CPP
#define RECOVERED_DISP_MOJI_INFO_TO_CHARIOT_CPP

class classANM_SPR;

extern classANM_SPR * DAT_005039b8;

extern "C" int spr_gp_disp(classANM_SPR *, int, int, int, int, int, int, int,
                           int, int, int);

void Disp_moji_info_to_chariot(unsigned char type)
{
    switch (type) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 9:
        spr_gp_disp(DAT_005039b8, type, 20, 4096, 0xe20, 0xfffff9, 2,
                    0x807f7f7f, 0x100, 0x100, 0);
        break;
    case 8:
        spr_gp_disp(DAT_005039b8, type, 20, 4096, 0xe20, 0xfffff9, 2,
                    0x807f7f7f, 0xcc, 0xcc, 0);
        break;
    }
}

#endif
