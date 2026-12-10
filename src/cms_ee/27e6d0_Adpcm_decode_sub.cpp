// Recovered from cms_ee.cpp: Adpcm_decode_sub at 0x27e6d0, 1064 bytes.
// big10 clean C

// Adpcm_decode_sub at 0x27e6d0, 1064 bytes.

#ifndef RECOVERED_ADPCM_DECODE_SUB_CPP
#define RECOVERED_ADPCM_DECODE_SUB_CPP

// IMA ADPCM decoder for the BGM stream. Stereo data packs left in the high
// nibble and right in the low nibble of each byte (mixed down to both
// channels when the mono flag is set); mono data plays each nibble on both
// channels. The predictor state lives in the stream handle.

struct CMS_BGM_STREAM {
    unsigned char _pad_0[0xd8];
    unsigned short mAttr;           // +0xd8
    unsigned short mMode;           // +0xda
    unsigned char _pad_dc[0x14c - 0xdc];
    int delta_pos_l;                // +0x14c
    int delta_pos_r;                // +0x150
    int prevlvl_l;                  // +0x154
    int prevlvl_r;                  // +0x158
};

extern short DAT_004a0150[16];
extern short DAT_004a0170[89];

unsigned char *Adpcm_decode_sub(CMS_BGM_STREAM *handle, unsigned char *rp, unsigned short *wp_l, unsigned short *wp_r, int cnt)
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

#endif
