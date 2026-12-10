// Recovered from c_briefing_task.cpp: image_entry at 0x336040, 1348 bytes.
// clean C

// classBRIEFING_TASK::image_entry at 0x336040 (c_briefing_task.cpp)
// Draws the briefing page text: the mission title, the salvo bonus of
// each crowd rank (as numbers or as five-star rows), the bonus for the
// area itself, then the map and the page sprites.

#ifndef RECOVERED_IMAGE_ENTRY_CPP
#define RECOVERED_IMAGE_ENTRY_CPP

class classMESSAGE {
public:
    short mess_print(unsigned short, unsigned char, short, short, unsigned int, unsigned int, unsigned char);
};
class classAUDIENCE {
public:
    int salvo_area_check(unsigned short, unsigned char);
};
class classANM_SPR {
public:
    void work_trans(int);
};

struct CONFIGDATA {
    unsigned char mVersion;
    unsigned char mRegion;
    unsigned char mFreq_mode;
    unsigned char mAge_limit;
    unsigned char mLanguage;        // +0x4
    unsigned char _pad_5[10];
    unsigned char mMess_type;       // +0xf
};

struct BRIEFING_DATA {
    unsigned short mArea;           // +0x0
    short m2;
    short mX;                       // +0x4
    short mY;                       // +0x6
};

class classBRIEFING_TASK {
public:
    unsigned char _pad_0[16];
    classANM_SPR *mpSpr;            // +0x10
    BRIEFING_DATA *mpData;          // +0x14
    unsigned char _pad_18[20];
    unsigned char mType;            // +0x2c
    void image_entry(void);
    void map_entry(void);
};

extern CONFIGDATA Configdata;
extern classMESSAGE Message;
extern classAUDIENCE DAT_004fe920;

void Num_print(int, short, short, unsigned int, unsigned int, unsigned char);

static inline unsigned char lang_type(void)
{
    return Configdata.mMess_type == 0 ? (Configdata.mLanguage == 2 ? 1 : Configdata.mLanguage) : 2;
}

void classBRIEFING_TASK::image_entry(void)
{
    int i;
    int salvo;
    int y;

    Message.mess_print(mType + 100, Configdata.mMess_type ? 4 : 1, 135, 66,
                       (Configdata.mLanguage != 1 ? 153 : 136) | 0x2002c00, 0xfffffc, 64);
    y = mpData->mY;
    for (i = 4; i >= 2; i--, y += 28) {
        salvo = DAT_004fe920.salvo_area_check(mpData->mArea, i);
        if (salvo == -1) {
            continue;
        }
        if (mType) {
            Num_print(salvo, mpData->mX, y, (Configdata.mLanguage != 1 ? 155 : 138) | 0x260c00, 0xfffffc, 64);
        } else {
            Message.mess_print(655, Configdata.mMess_type ? 3 : 0, mpData->mX - 60, y,
                               (Configdata.mLanguage != 1 ? 155 : 138) | 0xc00, 0xfffffc, 64);
            Message.mess_print(655, Configdata.mMess_type ? 3 : 0, mpData->mX - 48, y,
                               (Configdata.mLanguage != 1 ? 155 : 138) | 0xc00, 0xfffffc, 64);
            Message.mess_print(655, Configdata.mMess_type ? 3 : 0, mpData->mX - 36, y,
                               (Configdata.mLanguage != 1 ? 155 : 138) | 0xc00, 0xfffffc, 64);
            Message.mess_print(655, Configdata.mMess_type ? 3 : 0, mpData->mX - 24, y,
                               (Configdata.mLanguage != 1 ? 155 : 138) | 0xc00, 0xfffffc, 64);
            Message.mess_print(655, Configdata.mMess_type ? 3 : 0, mpData->mX - 12, y,
                               (Configdata.mLanguage != 1 ? 155 : 138) | 0xc00, 0xfffffc, 64);
        }
    }
    salvo = DAT_004fe920.salvo_area_check(mpData->mArea, 0);
    if (salvo) {
        if (lang_type() == 1 || lang_type() == 2) {
            Message.mess_print(133, Configdata.mMess_type ? 4 : 1, mpData->mX - 119, mpData->mY + 85,
                               (Configdata.mLanguage != 1 ? 136 : 119) | 0xc00, 0xfffffc, 64);
        } else {
            Message.mess_print(133, Configdata.mMess_type ? 4 : 1, mpData->mX - 119, mpData->mY + 85,
                               (Configdata.mLanguage != 1 ? 134 : 117) | 0xc00, 0xfffffc, 64);
        }
        Num_print(salvo, mpData->mX + 7, mpData->mY + 110, (Configdata.mLanguage != 1 ? 153 : 136) | 0x260400, 0xfffffc, 64);
    }
    map_entry();
    mpSpr->work_trans(-1);
}

#endif
