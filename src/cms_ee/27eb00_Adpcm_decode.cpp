// Adpcm_decode  0x27eb00  (292 bytes)  from cms_ee.c
// Decodes size samples of ADPCM from the stream ring buffer into the left
// and right output halves, splitting the work in two when the input runs
// past the end of the buffer, then records how far the read position got
// and consumes that much from the buffered byte count.

#ifndef RECOVERED_ADPCM_DECODE_CPP
#define RECOVERED_ADPCM_DECODE_CPP

struct CMS_BGM_STREAM {
    unsigned char _pad_0[0x18];
    unsigned char *CmsStrBuffAdr;  // +0x18
    unsigned char *CmsStrBuffEnd;  // +0x1c
    unsigned char _pad_20[0xc4 - 0x20];
    unsigned short CmsBgmSampleSize; // +0xc4
    unsigned char _pad_c6[0xd4 - 0xc6];
    int CmsStrReadPos;             // +0xd4
    unsigned short mAttr;           // +0xd8
    unsigned short mMode;           // +0xda
    unsigned char _pad_dc[0x104 - 0xdc];
    int CmsStrDataSize;            // +0x104
    unsigned char _pad_108[0x14c - 0x108];
    int delta_pos_l;                // +0x14c
    int delta_pos_r;                // +0x150
    int prevlvl_l;                  // +0x154
    int prevlvl_r;                  // +0x158
};

// Adpcm_decode_sub (0x27e6d0) is built in this unit: retail keeps a0 live
// across the call, which needs CodeWarrior to see the callee.
extern short DAT_004a0150[16];
extern short DAT_004a0170[89];

static unsigned char *Adpcm_decode_sub(CMS_BGM_STREAM *handle, unsigned char *rp, unsigned short *wp_l, unsigned short *wp_r, int cnt)
{
    int delta_pos_l;
    int delta_pos_r;
    int prevlvl_l;
    int prevlvl_r;
    unsigned char adpcmdat;
    int diff;

    delta_pos_l = handle->delta_pos_l;
    prevlvl_l = handle->prevlvl_l;
    delta_pos_r = handle->delta_pos_r;
    prevlvl_r = handle->prevlvl_r;
    if (handle->mAttr & 0x1000) {
        if (handle->mMode & 0x8000) {
            do {
                adpcmdat = *rp >> 4;
                diff = ((adpcmdat & 7) * 2 + 1) * DAT_004a0170[delta_pos_l];
                if (!(adpcmdat & 8)) {
                    prevlvl_l += diff >> 3;
                    if (prevlvl_l > 32767) prevlvl_l = 32767;
                } else {
                    prevlvl_l -= diff >> 3;
                    if (prevlvl_l < -32768) prevlvl_l = -32768;
                }
                delta_pos_l += DAT_004a0150[adpcmdat];
                if (delta_pos_l < 0) delta_pos_l = 0;
                else if (delta_pos_l > 88) delta_pos_l = 88;
                adpcmdat = *rp++ & 0xf;
                diff = ((adpcmdat & 7) * 2 + 1) * DAT_004a0170[delta_pos_r];
                if (!(adpcmdat & 8)) {
                    prevlvl_r += diff >> 3;
                    if (prevlvl_r > 32767) prevlvl_r = 32767;
                } else {
                    prevlvl_r -= diff >> 3;
                    if (prevlvl_r < -32768) prevlvl_r = -32768;
                }
                delta_pos_r += DAT_004a0150[adpcmdat];
                if (delta_pos_r < 0) delta_pos_r = 0;
                else if (delta_pos_r > 88) delta_pos_r = 88;
                *wp_l = *wp_r = (prevlvl_l + prevlvl_r) >> 1;
                cnt--;
                wp_l++;
                wp_r++;
            } while (cnt > 0);
        } else {
            do {
                adpcmdat = *rp >> 4;
                diff = ((adpcmdat & 7) * 2 + 1) * DAT_004a0170[delta_pos_l];
                if (!(adpcmdat & 8)) {
                    prevlvl_l += diff >> 3;
                    if (prevlvl_l > 32767) prevlvl_l = 32767;
                } else {
                    prevlvl_l -= diff >> 3;
                    if (prevlvl_l < -32768) prevlvl_l = -32768;
                }
                delta_pos_l += DAT_004a0150[adpcmdat];
                if (delta_pos_l < 0) delta_pos_l = 0;
                else if (delta_pos_l > 88) delta_pos_l = 88;
                adpcmdat = *rp++ & 0xf;
                diff = ((adpcmdat & 7) * 2 + 1) * DAT_004a0170[delta_pos_r];
                if (!(adpcmdat & 8)) {
                    prevlvl_r += diff >> 3;
                    if (prevlvl_r > 32767) prevlvl_r = 32767;
                } else {
                    prevlvl_r -= diff >> 3;
                    if (prevlvl_r < -32768) prevlvl_r = -32768;
                }
                delta_pos_r += DAT_004a0150[adpcmdat];
                if (delta_pos_r < 0) delta_pos_r = 0;
                else if (delta_pos_r > 88) delta_pos_r = 88;
                *wp_l = prevlvl_l;
                *wp_r = prevlvl_r;
                cnt--;
                wp_l++;
                wp_r++;
            } while (cnt > 0);
        }
    } else {
        do {
            if (!(cnt & 1)) {
                adpcmdat = *rp >> 4;
            } else {
                adpcmdat = *rp++ & 0xf;
            }
            diff = ((adpcmdat & 7) * 2 + 1) * DAT_004a0170[delta_pos_l];
            if (!(adpcmdat & 8)) {
                prevlvl_l += diff >> 3;
                if (prevlvl_l > 32767) prevlvl_l = 32767;
            } else {
                prevlvl_l -= diff >> 3;
                if (prevlvl_l < -32768) prevlvl_l = -32768;
            }
            delta_pos_l += DAT_004a0150[adpcmdat];
            if (delta_pos_l < 0) delta_pos_l = 0;
            else if (delta_pos_l > 88) delta_pos_l = 88;
            *wp_l = prevlvl_l;
            *wp_r = prevlvl_l;
            cnt--;
            wp_l++;
            wp_r++;
        } while (cnt > 0);
    }
    handle->delta_pos_l = delta_pos_l;
    handle->prevlvl_l = prevlvl_l;
    handle->delta_pos_r = delta_pos_r;
    handle->prevlvl_r = prevlvl_r;
    return rp;
}


void Adpcm_decode(unsigned char *src, unsigned short *dst, CMS_BGM_STREAM *str, int size)
{
    unsigned short *wp_r;
    int start;
    int temp;

    start = (int)str->CmsStrBuffAdr;
    temp = (int)(src + size * str->CmsBgmSampleSize / 4) - (int)str->CmsStrBuffEnd;
    if (temp >= 0) {
        temp *= 4 / str->CmsBgmSampleSize;
        size -= temp;
        Adpcm_decode_sub(str, src, dst, dst + 256, size);
        src = (unsigned char *)start;
        dst += size * 4 / str->CmsBgmSampleSize;
        wp_r = dst + 256;
        if (temp)
            src = Adpcm_decode_sub(str, src, dst, wp_r, temp);
    } else {
        src = Adpcm_decode_sub(str, src, dst, dst + 256, size);
    }
    str->CmsStrReadPos = src - str->CmsStrBuffAdr;
    if ((str->CmsStrDataSize -= str->CmsStrReadPos) < 0)
        str->CmsStrDataSize = 0;
}

#endif
