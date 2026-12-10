// Recovered from cms_ee.cpp: Cms_SearchSect at 0x27f510, 504 bytes.
// inline_miner clean C

#ifndef RECOVERED_CMS_SEARCHSECT_CPP
#define RECOVERED_CMS_SEARCHSECT_CPP

// Cms_SearchSect at 0x27f510 (cms_ee): plans the next stream reads. From the
// next sector it queues up to search_cnt sectors; a looping stream wraps at
// the loop end back to the loop begin (up to 4 read requests), a one-shot
// stream stops at the play end. Returns the sector count; a finished stream
// gets next sector -1 and mode bit 0x800.

struct CMS_BGM_STREAM {
    unsigned char _pad_0[0xc4];
    unsigned short CmsBgmSampleSize;    // +0xc4
    unsigned char _pad_c6[0xd8 - 0xc6];
    unsigned short CmsBgmMode;          // +0xd8
    unsigned char _pad_da[0x108 - 0xda];
    unsigned char CmsBgmReloadReq;      // +0x108
    unsigned char _pad_109;
    short CmsBgmSectNext;               // +0x10a
    unsigned char CmsBgmLoadReqCnt;     // +0x10c
    unsigned char _pad_10d[0x120 - 0x10d];
    int CmsBgmLoadSectIdx[4];           // +0x120
    unsigned short CmsBgmLoadSectSize[4]; // +0x130
    unsigned char _pad_138[0x13c - 0x138];
    unsigned int CmsBgmLoopBegin;       // +0x13c
    unsigned int CmsBgmLoopEnd;         // +0x140
    unsigned int CmsBgmPlayEnd;         // +0x144
};

int Cms_SearchSect(CMS_BGM_STREAM *handle, int search_cnt)
{
    int cnt;
    int sect;
    int start;
    int end;
    int req_cnt;

    req_cnt = 0;
    start = handle->CmsBgmSectNext;
    sect = start;
    if (handle->CmsBgmMode & 0x2000) {
        if (handle->CmsBgmMode & 0x4000) {
            end = handle->CmsBgmLoopEnd * handle->CmsBgmSampleSize / 4 + 128;
        } else {
            end = handle->CmsBgmLoopEnd * handle->CmsBgmSampleSize + 128;
        }
        handle->CmsBgmLoadSectIdx[0] = start;
        handle->CmsBgmLoadSectSize[0] = 0;
        for (cnt = 0; cnt < search_cnt; cnt++) {
            handle->CmsBgmLoadSectSize[req_cnt]++;
            sect++;
            if (sect == start) {
                search_cnt = cnt + 1;
                break;
            }
            if (sect > end / 2048) {
                if (handle->CmsBgmMode & 0x4000) {
                    sect = (handle->CmsBgmLoopBegin * handle->CmsBgmSampleSize / 4 + 128) / 2048;
                } else {
                    sect = (handle->CmsBgmLoopBegin * handle->CmsBgmSampleSize + 128) / 2048;
                }
                if (cnt >= search_cnt - 1 || req_cnt >= 3) {
                    break;
                }
                req_cnt++;
                handle->CmsBgmLoadSectIdx[req_cnt] = sect;
                handle->CmsBgmLoadSectSize[req_cnt] = 0;
            }
        }
        if (sect == start) {
            sect = -1;
        }
    } else {
        if (handle->CmsBgmSampleSize) {
            if (handle->CmsBgmMode & 0x4000) {
                end = handle->CmsBgmPlayEnd * handle->CmsBgmSampleSize / 4 + 128;
            } else {
                end = handle->CmsBgmPlayEnd * handle->CmsBgmSampleSize + 128;
            }
            if (end / 2048 < start + search_cnt) {
                search_cnt = end / 2048 - start + 1;
                sect = -1;
                if (search_cnt <= 0) {
                    handle->CmsBgmReloadReq = 0;
                    return 0;
                }
            }
        }
        handle->CmsBgmLoadSectIdx[0] = start;
        handle->CmsBgmLoadSectSize[0] = search_cnt;
        if (sect >= 0) {
            sect += search_cnt;
        }
    }
    handle->CmsBgmSectNext = sect;
    if (handle->CmsBgmSectNext < 0) {
        handle->CmsBgmMode |= 0x800;
    }
    handle->CmsBgmLoadReqCnt = req_cnt + 1;
    return search_cnt;
}

#endif
