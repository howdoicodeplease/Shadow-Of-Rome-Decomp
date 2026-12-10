#pragma opt_strength_reduction off
#pragma opt_strength_reduction off
class classEFC_SYS_COMMON {
public:
    void data_load(unsigned char*, unsigned char, unsigned char, unsigned int);
    void overlay_set_data_load(unsigned char*, unsigned char);
};
extern classEFC_SYS_COMMON DAT_004e7490;

extern int DAT_005510f4;

class RESOURCE_INFO {
public:
    unsigned char mFile_id;
    unsigned char mGroup;
    unsigned char mId;
    unsigned char mType;
    unsigned char *mpRes;
    unsigned int mSize;
};

class classRESOURCE {
public:
    void init_data_load();
    int resource_set(int, unsigned char, char *);
    char _pad0[0x248];
    RESOURCE_INFO mEffect_data[16];
    int mEffect_data_cnt;
    unsigned char *mpEfc_ovl_data[2];
    unsigned char mpEfc_ovl_type[2];
    unsigned char _pad1_2[2];
    int mEfc_ovl_data_cnt;
};

void classRESOURCE::init_data_load()
{
    DAT_005510f4 = 0;
    resource_set(0x125, 2, 0);
    for (unsigned int i = 0; i < mEffect_data_cnt; i++) {
        DAT_004e7490.data_load(mEffect_data[i].mpRes,
                               mEffect_data[i].mId,
                               mEffect_data[i].mType,
                               mEffect_data[i].mSize);
    }
    unsigned int j;
    for (j = 0; j < mEfc_ovl_data_cnt; j++) {
        unsigned int a1;
        if ((unsigned int)mEfc_ovl_data_cnt <= j) {
            a1 = 0;
        }
        else {
            a1 = (unsigned int)mpEfc_ovl_data[j];
        }
        unsigned char a2;
        if ((unsigned int)mEfc_ovl_data_cnt <= j) {
            a2 = 0;
        }
        else {
            a2 = mpEfc_ovl_type[j];
        }
        DAT_004e7490.overlay_set_data_load((unsigned char *)a1, a2);
    }
}
