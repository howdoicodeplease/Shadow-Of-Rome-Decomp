// Recovered from c_resource.cpp: player_data_load at 0x13bdc0, 624 bytes.
// classRESOURCE::player_data_load: pl_item_lv ternary inline, res_man_clear inline

#ifndef RECOVERED_PLAYER_DATA_LOAD_CPP
#define RECOVERED_PLAYER_DATA_LOAD_CPP

// classRESOURCE::player_data_load (0x13bdc0): makes sure the player's
// resource file for (id, type) is loaded. When it differs from the one in
// memory it frees the player VRAM frame, clears the two player resource
// managers and loads the file at 0xd40000; otherwise it re-links the
// resources already there. The second-player resource (file 0x201 at
// 0xdb0000) is handled the same way when the item level is 1, and dropped
// otherwise.

class classAREA;
class classTEX_HANDLE;

class FILE_LINK_INFO {
public:
    unsigned int mId;
    unsigned int mOfs;              // +0x4
    unsigned int mSize;
    unsigned int mPad;
};

class RES_MAN_DAT {
public:
    unsigned char mData[0x400];
};

class classVRAM {
public:
    void frame_free(unsigned char);
    void frame_init(unsigned char);
};

class classRESOURCE {
public:
    classTEX_HANDLE *(mpBg_tex_handle[2]);
    void (*mpArea_prog)(classAREA *, int);
    short mPl_resource;
    unsigned short mPl_resource_cnt;
    unsigned char *mpPl_resource_data;
    FILE_LINK_INFO *mpPl_resource_info;
    short mPl_resource_ex;
    unsigned short mPl_resource_cnt_ex;
    unsigned char *mpPl_resource_data_ex;
    FILE_LINK_INFO *mpPl_resource_info_ex;
    unsigned char _pad_24[0x31c - 0x24];
    unsigned int *mpPl_modle_data;  // +0x31c
    RES_MAN_DAT res_man_tbl[14];    // +0x320
    unsigned int res_man_num[14];   // +0x3b20

    void player_data_load(unsigned char id, unsigned char type);
    void resource_set(int, unsigned char, char *);
    unsigned char * resource_set_core(unsigned char *, FILE_LINK_INFO *);
    void res_man_clear(int no);
};

struct PL_FILE_TBL {
    int key;
    int file;
};

extern PL_FILE_TBL DAT_00427520[];
extern classVRAM DAT_004ecd50;
extern unsigned short DAT_004be338;

extern "C" void * memset(void *, int, unsigned int);

inline void classRESOURCE::res_man_clear(int no)
{
    memset(&res_man_tbl[no], 0, sizeof(RES_MAN_DAT));
    res_man_num[no] = 0;
}

static inline bool pl_kind_is_main(void)
{
    return ((DAT_004be338 >> 4) & 0xf) == 0 || ((DAT_004be338 >> 4) & 0xf) == 3;
}

static inline unsigned char pl_item_lv(void)
{
    return pl_kind_is_main() ? (unsigned char)0
                             : (((DAT_004be338 >> 4) & 0xf) == 1 ? (unsigned char)1
                                                                 : (unsigned char)2);
}

static inline int pl_file_get(unsigned char id, unsigned char type)
{
    int i;
    int file = -1;
    unsigned int key = (id << 8) | type;

    for (i = 0; DAT_00427520[i].key >= 0; i++) {
        if (key == DAT_00427520[i].key) {
            file = DAT_00427520[i].file;
            break;
        }
    }
    return file;
}

void classRESOURCE::player_data_load(unsigned char id, unsigned char type)
{
    FILE_LINK_INFO * pInfo;
    unsigned int i;
    int file;

    file = pl_file_get(id, type);
    if (mPl_resource >= 0 && mPl_resource == file) {
        pInfo = (FILE_LINK_INFO *)0xd40000;
        for (i = 0; i < mPl_resource_cnt; i++, pInfo++) {
            resource_set_core((unsigned char *)(pInfo->mOfs + 0xd40000), pInfo);
        }
    } else {
        if (mpPl_modle_data) {
            mpPl_modle_data = 0;
        }
        DAT_004ecd50.frame_free(2);
        DAT_004ecd50.frame_init(2);
        res_man_clear(2);
        res_man_clear(3);
        mPl_resource = -1;
        mPl_resource_cnt = 0;
        mPl_resource_ex = -1;
        mPl_resource_cnt_ex = 0;
        mPl_resource = file;
        mPl_resource_cnt = 0;
        mpPl_resource_data = (unsigned char *)0xd40200;
        mpPl_resource_info = (FILE_LINK_INFO *)0xd40000;
        resource_set(file, 0, 0);
    }
    if (pl_item_lv() != 1) {
        mPl_resource_ex = -1;
    } else {
        if (mPl_resource_ex >= 0) {
            pInfo = (FILE_LINK_INFO *)0xdb0000;
            for (i = 0; i < mPl_resource_cnt_ex; i++, pInfo++) {
                resource_set_core((unsigned char *)(pInfo->mOfs + 0xdb0000), pInfo);
            }
        } else {
            mPl_resource_ex = 1;
            mPl_resource_cnt_ex = 0;
            mpPl_resource_data_ex = (unsigned char *)0xdb0200;
            mpPl_resource_info_ex = (FILE_LINK_INFO *)0xdb0000;
            resource_set(0x201, 1, 0);
        }
    }
}

#endif
