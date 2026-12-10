// Recovered from c_free_man.cpp: background_load_main at 0x2efbe0, 468 bytes.
// clean C; stack status loop in a static inline; goto end for the single exit

// classFREE_MAN::background_load_main at 0x2efbe0 (c_free_man.cpp)
// Runs the newest background load request: the first call sorts the free
// stack for the file and starts the stream load (by file name on the host
// media, by file id otherwise); once the stream is idle it marks the stack
// slot loaded and drops the request.  Returns 1 while busy, -1 when the
// request was dropped and 0 when there is none.

#ifndef RECOVERED_BACKGROUND_LOAD_MAIN_CPP
#define RECOVERED_BACKGROUND_LOAD_MAIN_CPP

class CMS_BGM_STREAM {
public:
    unsigned char _pad_0[10];
    unsigned char mBusy;            // +0xa
};

class FREE_MAN_STACK {
public:
    unsigned char *adrs;
    int file_id;
    unsigned int file_size;
    signed char status;
    signed char heap_type;
    unsigned char _pad[2];
};

class classFREE_MAN {
public:
    FREE_MAN_STACK mStack[16];
    FREE_MAN_STACK mTmp[16];
    unsigned char mStack_cnt;
    unsigned char mTmp_cnt;
    signed char mReq_stack_no;
    signed char mBlank_stack_no;
    unsigned char *mpBlank_begin;
    unsigned char *mpBlank_end;
    unsigned short mBackground_req_cnt;
    unsigned char mBackground_status[16];
    unsigned short mBackground_req[16];
    int background_load_main(void);
    int free_man_sort(unsigned char *pBuf, unsigned int file_id, unsigned short, unsigned short allock_flag);
};

extern CMS_BGM_STREAM *DAT_004be2d0;
extern unsigned char *DAT_004ecd44;
extern unsigned char DAT_00524660;
extern char DAT_00551380[];
extern char *DAT_004283e0[];

extern "C" char *strcpy(char *, const char *);
extern "C" char *strcat(char *, const char *);
int Cms_DataLoadFname(CMS_BGM_STREAM *str, unsigned char *pBuf, char *name);
int Cms_DataLoadFileID(CMS_BGM_STREAM *str, unsigned char *pBuf, int file_id, unsigned char mode);

static inline void stat_set(classFREE_MAN *p, unsigned int file_id)
{
    int cnt;

    for (cnt = 0; cnt < p->mStack_cnt; cnt++) {
        if (file_id == p->mStack[cnt].file_id) {
            if (p->mStack[cnt].status == 0)
                p->mStack[cnt].status = 1;
            break;
        }
    }
}

int classFREE_MAN::background_load_main(void)
{
    int ret;
    int cnt;
    CMS_BGM_STREAM *str;
    unsigned int file_id;

    ret = 0;
    str = DAT_004be2d0;
    if (mBackground_req_cnt) {
        file_id = mBackground_req[mBackground_req_cnt - 1];
        ret = 1;
        if (mBackground_status[mBackground_req_cnt - 1] == 0) {
            mBackground_status[mBackground_req_cnt - 1] = 1;
            if (free_man_sort(DAT_004ecd44, file_id, 0, ret) > 0) {
                for (cnt = 0; cnt < mStack_cnt; cnt++) {
                    if (file_id == mStack[cnt].file_id)
                        break;
                }
                if (DAT_00524660 == 3) {
                    strcpy(DAT_00551380, "host0:d:\\glad\\IMAGE");
                    strcat(DAT_00551380, DAT_004283e0[file_id]);
                    Cms_DataLoadFname(str, mStack[cnt].adrs, DAT_00551380);
                } else {
                    Cms_DataLoadFileID(str, mStack[cnt].adrs, file_id, 0);
                }
                goto end;
            }
        } else {
            if (str->mBusy != 0)
                goto end;
            stat_set(this, file_id);
        }
        mBackground_req_cnt--;
        ret = -1;
    }
end:
    return ret;
}

#endif
