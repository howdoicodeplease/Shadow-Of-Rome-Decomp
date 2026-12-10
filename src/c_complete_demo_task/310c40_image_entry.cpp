// Recovered from c_complete_demo_task.cpp: image_entry at 0x310c40, 924 bytes.

#ifndef RECOVERED_IMAGE_ENTRY_CPP
#define RECOVERED_IMAGE_ENTRY_CPP

class classANM_SPR;

extern "C" int spr_gp_disp(classANM_SPR *, unsigned int, unsigned int, int, int, int, int, unsigned int, int, int, unsigned short);

extern signed char DAT_004be2ff;
extern int DAT_00469f58;

class classCOMPLETE_DEMO_TASK {
public:
    char pad0[0x10];
    char m10[0xfbc - 0x10];
    int mfbc;
    unsigned int mfc0;

    void back_image_entry();
    void image_entry();
};

static inline unsigned int num_limit(unsigned int n)
{
    if (n >= 99) n = 99;
    return n;
}

void classCOMPLETE_DEMO_TASK::image_entry()
{
    int hour;
    int minute;
    int second;
    classANM_SPR *pSpr;

    back_image_entry();
    if (DAT_004be2ff == 13) {
        hour = mfbc / 216000;
        minute = (mfbc - hour * 216000) / 3600;
        second = mfbc % 3600 / 60;
        spr_gp_disp((classANM_SPR *)m10, mfc0, 0, 0, 0, DAT_00469f58, 3, 0x80808080, 256, 256, 0);
        hour = num_limit(hour);
        spr_gp_disp((classANM_SPR *)m10, hour / 10, 0, 144, 176, DAT_00469f58, 3, 0x80808080, 256, 256, 0);
        spr_gp_disp((classANM_SPR *)m10, hour % 10, 0, 176, 176, DAT_00469f58, 3, 0x80808080, 256, 256, 0);
        spr_gp_disp((classANM_SPR *)m10, 10, 0, 208, 176, DAT_00469f58, 3, 0x80808080, 256, 256, 0);
        minute = num_limit(minute);
        spr_gp_disp((classANM_SPR *)m10, minute / 10, 0, 224, 176, DAT_00469f58, 3, 0x80808080, 256, 256, 0);
        spr_gp_disp((classANM_SPR *)m10, minute % 10, 0, 256, 176, DAT_00469f58, 3, 0x80808080, 256, 256, 0);
        spr_gp_disp((classANM_SPR *)m10, 10, 0, 288, 176, DAT_00469f58, 3, 0x80808080, 256, 256, 0);
        second = num_limit(second);
        spr_gp_disp((classANM_SPR *)m10, second / 10, 0, 304, 176, DAT_00469f58, 3, 0x80808080, 256, 256, 0);
        spr_gp_disp((classANM_SPR *)m10, second % 10, 0, 336, 176, DAT_00469f58, 3, 0x80808080, 256, 256, 0);
    }
}

#endif
