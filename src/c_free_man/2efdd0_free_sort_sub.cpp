// Recovered from c_free_man.cpp: free_sort_sub at 0x2efdd0, 1656 bytes.
// free_sort_sub: inline copy_up/copy_down, local num for loop bound, size reused in tmp loop

// Recovered from c_free_man.cpp: free_sort_sub at 0x2efdd0, 1656 bytes.
// classFREE_MAN::free_sort_sub: make room for file_id in the free-area stack and move the requested data to the blank slot

#ifndef RECOVERED_FREE_SORT_SUB_CPP
#define RECOVERED_FREE_SORT_SUB_CPP

class classHEAP;

struct FREE_STACK {
    unsigned char *pAdrs;           // +0x0
    unsigned int file_id;           // +0x4
    unsigned int size;              // +0x8
    signed char status;             // +0xc
    signed char alloc_flag;         // +0xd
    unsigned char _pad_e[2];
};

struct FREE_FILE_TBL {
    int file_no;
    int sector;
};

extern FREE_FILE_TBL DAT_0045b1a0[];
extern classHEAP DAT_004bd6c0;

extern "C" {
void *FUN_00125ba0(void *, const void *, unsigned int);
void free(classHEAP *, void *);
}

class classFREE_MAN {
public:
    FREE_STACK mStack[16];          // +0x0
    FREE_STACK mTmp[16];            // +0x100
    unsigned char mStack_cnt;       // +0x200
    unsigned char mTmp_cnt;         // +0x201
    signed char mReq_stack_no;      // +0x202
    signed char mBlank_stack_no;    // +0x203
    unsigned char *mpBlank_begin;   // +0x204
    unsigned char *mpBlank_end;     // +0x208
    int free_sort_sub(unsigned char *pBuf, unsigned int file_id, unsigned char *pCopy_buff,
                      unsigned char add);

    void copy_up(unsigned char *pDst, unsigned char *pSrc, unsigned int size,
                 unsigned char *pCopy_buff)
    {
        unsigned int ofs;

        for (ofs = 0; ofs < size; ofs += 2048) {
            FUN_00125ba0(pCopy_buff, pSrc + ofs, 2048);
            FUN_00125ba0(pDst + ofs, pCopy_buff, 2048);
        }
    }
    void copy_down(unsigned char *pDst, unsigned char *pSrc, unsigned int size,
                   unsigned char *pCopy_buff)
    {
        while (size != 0) {
            FUN_00125ba0(pCopy_buff, pSrc + size - 2048, 2048);
            FUN_00125ba0(pDst + size - 2048, pCopy_buff, 2048);
            size -= 2048;
        }
    }
};

int classFREE_MAN::free_sort_sub(unsigned char *pBuf, unsigned int file_id,
                                 unsigned char *pCopy_buff, unsigned char add)
{
    int ret;
    unsigned char *pTmp;
    unsigned char *pData;
    unsigned int data_size;
    unsigned int data_status;
    unsigned int size;
    int cnt;
    int blank_size;
    int num;
    FREE_FILE_TBL *pTbl;

    pTmp = 0;
    ret = 1;
    pTbl = &DAT_0045b1a0[file_id];
    size = pTbl->sector << 11;
    if (mStack_cnt == 0) {
        blank_size = mpBlank_begin - pBuf;
    } else {
        blank_size = mStack[mStack_cnt - 1].pAdrs - pBuf;
    }
    while (blank_size < 0) {
        if (mStack_cnt == 0) {
            return 0;
        }
        blank_size += mStack[--mStack_cnt].size;
        if (mBlank_stack_no >= mStack_cnt) {
            mBlank_stack_no = mStack_cnt - 1;
        }
    }
    for (cnt = mStack_cnt - 1; size > blank_size; cnt--) {
        if (mBlank_stack_no > cnt || cnt < 0) {
            ret = 0;
            break;
        }
        if (cnt == mReq_stack_no) {
            copy_up(mpBlank_end, mStack[cnt].pAdrs, mStack[cnt].size, pCopy_buff);
            pTmp = mpBlank_end;
            data_size = mStack[cnt].size;
            data_status = mStack[cnt].status;
            mpBlank_end = pTmp + data_size;
            mpBlank_end += 2047;
            mpBlank_end = (unsigned char *)((unsigned int)mpBlank_end & ~2047);
            mStack_cnt--;
        } else {
            mStack_cnt--;
            blank_size += mStack[cnt].size;
        }
    }
    cnt = mStack_cnt - 1;
    if (mStack_cnt > 0 && cnt >= mBlank_stack_no) {
        do {
            mStack[cnt + 1].pAdrs = mStack[cnt].pAdrs - size;
            if (mStack[cnt + 1].pAdrs >= mpBlank_end) {
                copy_up(mStack[cnt + 1].pAdrs, mStack[cnt].pAdrs, mStack[cnt].size, pCopy_buff);
                mStack[cnt + 1].file_id = mStack[cnt].file_id;
                mStack[cnt + 1].size = mStack[cnt].size;
                mStack[cnt + 1].status = mStack[cnt].status;
            } else {
                mStack_cnt--;
            }
            cnt--;
        } while (mBlank_stack_no <= cnt);
    }
    if (mBlank_stack_no >= 0) {
        mStack_cnt++;
        mStack[mBlank_stack_no].pAdrs = mpBlank_begin - size;
        mStack[mBlank_stack_no].file_id = file_id;
        mStack[mBlank_stack_no].size = size;
        mStack[mBlank_stack_no].status = 0;
    }
    if (pTmp != 0) {
        copy_down(mpBlank_begin - size, pTmp, data_size, pCopy_buff);
        mStack[mBlank_stack_no].status = data_status;
    } else {
        num = mStack_cnt;
        for (cnt = mBlank_stack_no + 1; cnt < num; cnt++) {
            if (file_id == mStack[cnt].file_id) {
                copy_down(mStack[mBlank_stack_no].pAdrs, mStack[cnt].pAdrs, mStack[cnt].size,
                          pCopy_buff);
                mStack[mBlank_stack_no].status = mStack[cnt].status;
                mStack_cnt--;
                for (; cnt < (num = mStack_cnt); cnt++) {
                    mStack[cnt].pAdrs = mStack[cnt - 1].pAdrs - mStack[cnt + 1].size;
                    copy_down(mStack[cnt].pAdrs, mStack[cnt + 1].pAdrs, mStack[cnt + 1].size,
                              pCopy_buff);
                    mStack[cnt].file_id = mStack[cnt + 1].file_id;
                    mStack[cnt].size = mStack[cnt + 1].size;
                    mStack[cnt].status = mStack[cnt + 1].status;
                    mStack[cnt + 1].pAdrs = mStack[cnt].pAdrs - mStack[cnt].size;
                }
            }
        }
    }
    for (cnt = 0; cnt < mTmp_cnt; cnt++) {
        size = mTmp[cnt].size;
        pData = mStack[mStack_cnt - 1].pAdrs - size;
        if (pData >= pBuf) {
            copy_down(pData, mTmp[cnt].pAdrs, size, pCopy_buff);
            mStack[mStack_cnt].pAdrs = pData;
            mStack[mStack_cnt].file_id = mTmp[cnt].file_id;
            mStack[mStack_cnt].size = size;
            mStack[mStack_cnt].status = mTmp[cnt].status;
            mStack_cnt++;
        }
        if (mTmp[cnt].alloc_flag) {
            free(&DAT_004bd6c0, mTmp[cnt].pAdrs);
        }
    }
    return ret;
}

#endif
