// Recovered from c_resource.cpp: set_vram at 0x13b120, 588 bytes.
// classRESOURCE::set_vram: switches with single cases, lang inline via int

#ifndef RECOVERED_SET_VRAM_CPP
#define RECOVERED_SET_VRAM_CPP

// classRESOURCE::set_vram (0x13b120): uploads a texture resource. For OIM
// images (res_type 1) the 4/8-bit swizzled formats are converted to their
// plain forms (size scaled to match). Kind 0x10 textures tagged per
// language (types 9 and 10) or per mode (types 1, 2, 5, 6) are skipped
// when the tag does not match, and the tag is cleared. Then it is
// allocated in VRAM; font textures (kind 0x10, type 0) go to the print
// system too.

class classPRINT {
public:
    void tex_entry(class classTEX_HANDLE *);
};
class classTEX_HANDLE;
class classVRAM {
public:
    classTEX_HANDLE * alloc(void *, unsigned char, unsigned int, unsigned int);
};

class OIM_HEADER {
public:
    signed char Oim_head[4];
    unsigned int File_size;
    unsigned char Group;
    unsigned char Id;
    unsigned char Type;
    unsigned char Pix_num;
    unsigned char Clut_num;
    unsigned char Trans_flg;
    unsigned char Trans_page;
    unsigned char padding[1];
};

class PIX_HEADER {
public:
    unsigned int Ofs;
    unsigned int Size;
    unsigned char Width;
    unsigned char Height;
    unsigned char Depth;
    unsigned char Mipmap_level;
    unsigned char Use_clut_group;
    unsigned char padding[3];
};

class classCONFIGDATA {
public:
    unsigned char mVersion;
    unsigned char mRegion;
    unsigned char mFreq_mode;
    unsigned char mAge_limit;
    unsigned char mLanguage;
    signed char mDisp_user_ofs_x;
    signed char mDisp_user_ofs_y;
    unsigned char mCaption;
    unsigned char mAudio;
    unsigned char mBgm_volume;
    unsigned char mSe_volume;
    unsigned char mVoice_volume;
    unsigned char mVibration;
    unsigned char mCam_type;
    unsigned char mPad_type;
    unsigned char mMess_type;
};

class classRESOURCE {
public:
    classTEX_HANDLE * set_vram(unsigned char * pSrc, unsigned char res_type, unsigned int kind);
};

extern classVRAM DAT_004ecd50;
extern classPRINT DAT_004c3520;
extern classCONFIGDATA Configdata;

inline unsigned char lang_get(void)
{
    int lang;
    if (!Configdata.mMess_type) {
        lang = Configdata.mLanguage == 2 ? 1 : Configdata.mLanguage;
    } else {
        lang = 2;
    }
    return lang;
}

classTEX_HANDLE * classRESOURCE::set_vram(unsigned char * pSrc, unsigned char res_type, unsigned int kind)
{
    classTEX_HANDLE * pHandle;
    OIM_HEADER * pOh;
    PIX_HEADER * pPh;
    int ii;

    if (res_type == 1) {
        pOh = (OIM_HEADER *)pSrc;
        pPh = (PIX_HEADER *)(pSrc + sizeof(OIM_HEADER));
        int num = pOh->Pix_num;
        for (ii = 0; ii < num; ii++, pPh++) {
            switch (pPh->Depth) {
            case 0x1b:
            case 0x2c:
            case 0x24:
                break;
            case 0x13:
                pPh->Depth = 0x1b;
                pPh->Size <<= 2;
                break;
            case 0x14:
                pPh->Depth = 0x2c;
                pPh->Size <<= 3;
                break;
            }
        }
    }
    switch (kind & 0xff) {
    case 0x10:
        switch ((kind >> 8) & 0xff) {
        case 1:
        case 2:
        case 5:
        case 6:
            if (!((kind >> 16) & 0xff) || ((kind >> 16) & 0xff) == Configdata.mRegion) {
                kind &= 0xff00ffff;
            } else {
                return 0;
            }
            break;
        case 9:
        case 10:
            if (!((kind >> 16) & 0xff) || ((kind >> 16) & 0xff) == lang_get()) {
                kind &= 0xff00ffff;
            } else {
                return 0;
            }
            break;
        }
        break;
    }
    pHandle = DAT_004ecd50.alloc(pSrc, res_type, kind, 0);
    switch (kind & 0xff) {
    case 0x10:
        switch ((kind >> 8) & 0xff) {
        case 0:
            DAT_004c3520.tex_entry(pHandle);
            break;
        }
        break;
    case 0x12:
        break;
    }
    return pHandle;
}

#endif
