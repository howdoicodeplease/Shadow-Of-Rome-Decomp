// Recovered from area071.cpp: area071_init at 0x332d40, 472 bytes.
// area071_init: event switch

#ifndef RECOVERED_AREA071_INIT_CPP
#define RECOVERED_AREA071_INIT_CPP

// area071_init (0x332d40): sets up arena area 071. Points the colosseum at
// its data table and initializes it, then by event: event 0 loads the
// enemies (with the append info), suspends two route rectangles and
// resets the audience; event 1 loads the weapons and suspends three route
// rectangles; events 1 and 3 select colosseum mode 2.

class classAREA {
public:
    unsigned char mRno0;
    unsigned char mRno1;
    unsigned char _pad_2[0x3b - 2];
    unsigned char m3b;              // +0x3b
};

class classCOLOSSEUM {
public:
    void init();
};
class classSALVO_CHECK {
public:
    void init();
};
struct EM_APPEND_INFO;
class classENEMY_MAN {
public:
    void enemy_set_by_file(int);
    void append_info_entry(EM_APPEND_INFO *);
};
class classWORLD_ROUTE {
public:
    void area_rect_suspend_set(int, int, float *, float *);
};
class classAUDIENCE {
public:
    void init(int);
};
class classWEAPON_MAN {
public:
    int mLoaded;
    void wep_set_by_file(int);
};

extern short DAT_004be2e0;
extern classCOLOSSEUM DAT_0055f830;
extern unsigned char DAT_0055f8e7;
extern void * DAT_0055f8ec;
extern unsigned short DAT_0055f8f4;
extern classSALVO_CHECK DAT_0055fd00;
extern classENEMY_MAN DAT_004e7ce0;
extern EM_APPEND_INFO DAT_00478df0;
extern classWORLD_ROUTE DAT_00526f50;
extern classAUDIENCE DAT_004fe920;
extern classWEAPON_MAN DAT_005558d0;
extern int DAT_004c8a54;
extern unsigned char DAT_004c8a58;
extern unsigned char DAT_00476530[];
extern float DAT_0046ec40[4];
extern float DAT_0046ec50[4];
extern float DAT_0046ec60[4];
extern float DAT_0046ec70[4];
extern float DAT_0046ec80[4];
extern float DAT_0046ec90[4];

void area071_init(classAREA * pArea)
{
    pArea->m3b = 1;
    DAT_0055f8ec = DAT_00476530;
    DAT_0055f830.init();
    switch (DAT_004be2e0) {
    case 0:
        DAT_0055fd00.init();
        DAT_004e7ce0.enemy_set_by_file(0);
        DAT_004e7ce0.append_info_entry(&DAT_00478df0);
        DAT_00526f50.area_rect_suspend_set(1, -1, DAT_0046ec40, DAT_0046ec50);
        DAT_00526f50.area_rect_suspend_set(1, -1, DAT_0046ec60, DAT_0046ec70);
        DAT_0055f8f4 = 0;
        DAT_0055f8e7 = 0;
        DAT_004fe920.init(0);
        DAT_004c8a54 = 0;
        DAT_004c8a58 = 1;
        break;
    case 1:
        DAT_005558d0.wep_set_by_file(1);
        DAT_005558d0.mLoaded = 1;
        DAT_00526f50.area_rect_suspend_set(1, -1, DAT_0046ec40, DAT_0046ec50);
        DAT_00526f50.area_rect_suspend_set(0, -1, DAT_0046ec60, DAT_0046ec70);
        DAT_00526f50.area_rect_suspend_set(1, -1, DAT_0046ec80, DAT_0046ec90);
        DAT_0055f8e7 = 0;
        DAT_0055f8f4 = 2;
        break;
    case 3:
        DAT_0055f8e7 = 0;
        DAT_0055f8f4 = 2;
        break;
    }
    pArea->mRno0 = 0;
    pArea->mRno1 = 0;
}

#endif
