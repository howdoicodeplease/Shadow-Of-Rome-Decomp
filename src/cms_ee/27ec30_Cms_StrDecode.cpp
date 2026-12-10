// Recovered from cms_ee.cpp: Cms_StrDecode at 0x27ec30, 1780 bytes.
// clean C

// Recovered from cms_ee.cpp: Cms_StrDecode at 0x27ec30, 1780 bytes.
// Moves `size` sample blocks from the stream ring buffer into the decode
// buffer: a plain copy of both channels for PCM, Adpcm_decode for ADPCM.
// Handles the loop point, the end of the tune and the reload request.
// Returns 0 while data is left, -1 at the end, 1 when nothing was done.

#ifndef RECOVERED_CMS_STRDECODE_CPP
#define RECOVERED_CMS_STRDECODE_CPP

struct CMS_BGM_STREAM {
    unsigned char _pad_0[24];
    unsigned short *CmsStrBuffAdr;      // +0x18
    unsigned short *CmsStrBuffEnd;      // +0x1c
    unsigned int CmsStrBuffSize;        // +0x20
    unsigned char _pad_24[160];
    unsigned short CmsBgmSampleSize;    // +0xc4
    unsigned char _pad_c8[12];
    unsigned int CmsStrBgmDecOfs;       // +0xd4
    unsigned short CmsBgmMode;          // +0xd8
    unsigned short *CmsBgmDecAdr;       // +0xdc
    unsigned int CmsBgmDecSize;         // +0xe0
    unsigned int CmsBgmDecCnt;          // +0xe4
    unsigned char _pad_e8[4];
    unsigned short *CmsBgmLoadCur;      // +0xec
    unsigned char _pad_f0[12];
    unsigned int CmsBgmReloadOfs;       // +0xfc
    unsigned char _pad_100[8];
    char CmsBgmReloadReq;               // +0x108
    unsigned char CmsBgmDecBuffNo;      // +0x109
    short CmsBgmSectNext;               // +0x10a
    unsigned char _pad_10c[44];
    unsigned int CmsBgmLoopCurr;        // +0x138
    unsigned int CmsBgmLoopBegin;       // +0x13c
    unsigned int CmsBgmLoopEnd;         // +0x140
    unsigned int CmsBgmPlayEnd;         // +0x144
    short CmsAdpcmLoopLLvl;             // +0x148
    short CmsAdpcmLoopRLvl;             // +0x14a
    int CmsAdpcmDeltaPos[2];            // +0x14c
    int CmsAdpcmPrevLvl[2];             // +0x154
};

void Adpcm_decode(unsigned char *, unsigned short *, CMS_BGM_STREAM *, int);

int Cms_StrDecode(CMS_BGM_STREAM *handle, int size)
{
    unsigned short *rp;
    unsigned short *wp;
    int cnt;
    int cnt2;
    int decofs_old;
    unsigned int end;
    int ret = 1;
    unsigned short *wp_r;

    if (size == 0 || size + handle->CmsBgmDecCnt > handle->CmsBgmDecSize) {
        size = handle->CmsBgmDecSize - handle->CmsBgmDecCnt;
    }
    if (!(handle->CmsBgmMode & 0x4000)) {
        if (handle->CmsBgmDecSize > handle->CmsBgmDecCnt) {
            decofs_old = handle->CmsStrBgmDecOfs;
            ret = 0;
            do {
                cnt = 256 - (handle->CmsBgmDecCnt & 0xff);
                if (handle->CmsBgmMode & 0x2000) {
                    if (handle->CmsBgmLoopCurr + cnt < handle->CmsBgmLoopEnd) {
                    } else {
                        cnt = handle->CmsBgmLoopEnd - handle->CmsBgmLoopCurr;
                    }
                } else {
                    if (handle->CmsBgmLoopCurr + cnt >= handle->CmsBgmLoopEnd) {
                        cnt = handle->CmsBgmLoopEnd - handle->CmsBgmLoopCurr;
                    }
                }
                if (size < cnt) {
                    cnt = size;
                    size = 0;
                } else {
                    size -= cnt;
                }
                handle->CmsBgmLoopCurr += cnt;
                handle->CmsBgmDecCnt += cnt;
                cnt2 = cnt;
                rp = (unsigned short *)((unsigned char *)handle->CmsStrBuffAdr + (handle->CmsStrBgmDecOfs & ~1));
                wp = (unsigned short *)((unsigned char *)handle->CmsBgmDecAdr + ((handle->CmsBgmDecBuffNo << 15) & ~1)) + handle->CmsBgmDecCnt * 2;
                if (rp + cnt > handle->CmsStrBuffEnd) {
                    do {
                        *wp++ = *rp++;
                        cnt--;
                    } while (rp < handle->CmsStrBuffEnd);
                    rp = handle->CmsStrBuffAdr;
                }
                do {
                    *wp++ = *rp++;
                } while (--cnt);
                rp = (unsigned short *)((unsigned char *)handle->CmsStrBuffAdr + (handle->CmsStrBgmDecOfs & ~1)) + 256;
                wp = (unsigned short *)((unsigned char *)handle->CmsBgmDecAdr + ((handle->CmsBgmDecBuffNo << 15) & ~1)) + handle->CmsBgmDecCnt * 2 + 256;
                if (rp + cnt2 > handle->CmsStrBuffEnd) {
                    do {
                        *wp++ = *rp++;
                        cnt2--;
                    } while (rp < handle->CmsStrBuffEnd);
                    rp = handle->CmsStrBuffAdr;
                }
                do {
                    *wp++ = *rp++;
                } while (--cnt2);
                handle->CmsStrBgmDecOfs = (unsigned char *)rp - (unsigned char *)handle->CmsStrBuffAdr;
                if (handle->CmsBgmMode & 0x2000) {
                    if (handle->CmsBgmLoopCurr >= handle->CmsBgmLoopEnd) {
                        if ((handle->CmsBgmLoopCurr = handle->CmsBgmLoopBegin) == 0xffffffff) {
                            handle->CmsBgmLoopCurr = 0;
                        }
                        handle->CmsStrBgmDecOfs += 2047;
                        handle->CmsStrBgmDecOfs &= ~2047;
                        if ((handle->CmsStrBgmDecOfs += ((handle->CmsBgmLoopBegin & 0xff) * 2 + (handle->CmsBgmLoopBegin & ~0xff) * 4 + 128) & 0x7ff) >= handle->CmsStrBuffSize) {
                            handle->CmsStrBgmDecOfs -= handle->CmsStrBuffSize;
                        }
                    }
                } else {
                    if (handle->CmsBgmLoopCurr >= handle->CmsBgmPlayEnd) {
                        ret = -1;
                        break;
                    }
                }
            } while (size > 0);
            if (decofs_old < handle->CmsBgmReloadOfs) {
                if (handle->CmsStrBgmDecOfs >= handle->CmsBgmReloadOfs || handle->CmsStrBgmDecOfs < decofs_old) {
                    handle->CmsBgmReloadReq = 1;
                }
            } else {
                if (handle->CmsStrBgmDecOfs < decofs_old && handle->CmsStrBgmDecOfs >= handle->CmsBgmReloadOfs) {
                    handle->CmsBgmReloadReq = 1;
                }
            }
        }
    } else {
        if (handle->CmsBgmDecSize > handle->CmsBgmDecCnt) {
            decofs_old = handle->CmsStrBgmDecOfs;
            ret = 0;
            do {
                cnt = 256 - (handle->CmsBgmDecCnt & 0xff);
                if (handle->CmsBgmMode & 0x2000) {
                    if (handle->CmsBgmLoopCurr + cnt < handle->CmsBgmLoopEnd) {
                    } else {
                        cnt = handle->CmsBgmLoopEnd - handle->CmsBgmLoopCurr;
                    }
                } else {
                    if (handle->CmsBgmLoopCurr + cnt >= handle->CmsBgmPlayEnd) {
                        cnt = handle->CmsBgmPlayEnd - handle->CmsBgmLoopCurr;
                    }
                }
                if (handle->CmsBgmLoopCurr < handle->CmsBgmLoopBegin && handle->CmsBgmLoopCurr + cnt >= handle->CmsBgmLoopBegin) {
                    if (handle->CmsBgmLoopCurr < handle->CmsBgmLoopBegin) {
                        cnt = handle->CmsBgmLoopBegin - handle->CmsBgmLoopCurr;
                    }
                } else if (handle->CmsBgmLoopCurr == handle->CmsBgmLoopBegin) {
                    handle->CmsAdpcmPrevLvl[0] = handle->CmsAdpcmLoopLLvl;
                    handle->CmsAdpcmPrevLvl[1] = handle->CmsAdpcmLoopRLvl;
                    handle->CmsAdpcmDeltaPos[0] = 0;
                    handle->CmsAdpcmDeltaPos[1] = 0;
                }
                if (size < cnt) {
                    cnt = size;
                }
                rp = (unsigned short *)((unsigned char *)handle->CmsStrBuffAdr + handle->CmsStrBgmDecOfs);
                end = (unsigned int)rp + cnt * handle->CmsBgmSampleSize / 4;
                if ((unsigned int)handle->CmsStrBuffEnd < end) {
                    end -= (unsigned int)handle->CmsStrBuffEnd;
                    end += (unsigned int)handle->CmsStrBuffAdr;
                }
                if (handle->CmsBgmSectNext >= 0) {
                    if (end < (unsigned int)rp) {
                        if ((unsigned int)rp < (unsigned int)handle->CmsBgmLoadCur || (unsigned int)handle->CmsBgmLoadCur < end) {
                            return 0;
                        }
                    } else {
                        if ((unsigned int)rp < (unsigned int)handle->CmsBgmLoadCur && (unsigned int)handle->CmsBgmLoadCur < end) {
                            return 0;
                        }
                    }
                }
                wp = (unsigned short *)((unsigned char *)handle->CmsBgmDecAdr + ((handle->CmsBgmDecBuffNo << 15) & ~1));
                wp += (handle->CmsBgmDecCnt & 0xff) + (handle->CmsBgmDecCnt & ~0xff) * 2;
                handle->CmsBgmLoopCurr += cnt;
                handle->CmsBgmDecCnt += cnt;
                size -= cnt;
                Adpcm_decode((unsigned char *)rp, wp, handle, cnt);
                if (handle->CmsBgmMode & 0x2000) {
                    if (handle->CmsBgmLoopCurr >= handle->CmsBgmLoopEnd) {
                        handle->CmsBgmLoopCurr = handle->CmsBgmLoopBegin;
                        handle->CmsStrBgmDecOfs += 2047;
                        handle->CmsStrBgmDecOfs &= ~2047;
                        if ((handle->CmsStrBgmDecOfs += ((handle->CmsBgmLoopBegin * handle->CmsBgmSampleSize >> 2) + 128) & 0x7ff) >= handle->CmsStrBuffSize) {
                            handle->CmsStrBgmDecOfs -= handle->CmsStrBuffSize;
                        }
                    }
                } else {
                    if (handle->CmsBgmLoopCurr >= handle->CmsBgmPlayEnd) {
                        wp = (unsigned short *)((unsigned char *)handle->CmsBgmDecAdr + ((handle->CmsBgmDecBuffNo << 15) & ~1));
                        wp += (handle->CmsBgmDecCnt & 0xff) + (handle->CmsBgmDecCnt & ~0xff) * 2;
                        cnt = ((handle->CmsBgmDecCnt + 255) & ~0xff) - handle->CmsBgmDecCnt;
                        handle->CmsBgmDecCnt += cnt;
                        wp_r = wp + 256;
                        while (cnt--) {
                            *wp++ = 0;
                            *wp_r++ = 0;
                        }
                        ret = -1;
                        break;
                    }
                }
            } while (size > 0);
            if (!(handle->CmsBgmMode & 0x800)) {
                if (decofs_old < handle->CmsBgmReloadOfs) {
                    if (handle->CmsStrBgmDecOfs >= handle->CmsBgmReloadOfs || !(decofs_old < handle->CmsStrBgmDecOfs)) {
                        handle->CmsBgmReloadReq = 1;
                    }
                } else {
                    if (handle->CmsStrBgmDecOfs < decofs_old && handle->CmsStrBgmDecOfs >= handle->CmsBgmReloadOfs) {
                        handle->CmsBgmReloadReq = 1;
                    }
                }
            }
        }
    }
    return ret;
}

#endif
