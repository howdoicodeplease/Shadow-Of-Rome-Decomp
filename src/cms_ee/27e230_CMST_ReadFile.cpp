// Recovered from cms_ee.cpp: CMST_ReadFile at 0x27e230, 256 bytes.
// group1 clean C

#ifndef RECOVERED_CMST_READFILE_CPP
#define RECOVERED_CMST_READFILE_CPP

// Recovered from cms_ee.c: CMST_ReadFile at 0x27e230, 256 bytes.
// Queues a read of the stream file into adr. With no sector count, it comes
// from the file itself (opened by name, rounded up to 2 KB sectors) when
// there is no file id, or from the image bank's file table otherwise.

struct CMS_LOAD_HANDLE {
    unsigned char _pad_0[2];
    unsigned char mReq;             // +0x2
};

struct CMS_FILE_ENTRY {
    unsigned int mSect_idx;
    unsigned int mSect_size;
};

struct CMS_BGM_STREAM {
    unsigned char _pad_0[4];
    CMS_LOAD_HANDLE *CmsLoadHandle;     // +0x04
    unsigned char CmsStrId;             // +0x08
    unsigned char CmsStrMode;           // +0x09
    unsigned short CmsStrStatus;        // +0x0a
    unsigned char CmsStrRno0;           // +0x0c
    unsigned char CmsStrRno1;           // +0x0d
    unsigned char CmsStrCnt0;           // +0x0e
    unsigned char CmsStrCnt1;           // +0x0f
    unsigned char CmsStrImageBank;      // +0x10
    unsigned char _pad_11[0x24 - 0x11];
    int CmsStrFileID;                   // +0x24
    char CmsStrFilename[96];            // +0x28
};

extern "C" int sceOpen(const char *name, int flags);
extern "C" int sceLseek(int fd, int offset, int where);
extern "C" int sceClose(int fd);
int Cms_StrSetLoadReqData(CMS_LOAD_HANDLE *handle, unsigned char *adr, unsigned int sect_idx, unsigned short sect_size);

extern CMS_FILE_ENTRY *DAT_00524180[];

int CMST_ReadFile(CMS_BGM_STREAM *handle, unsigned char *adr, unsigned int sect_idx, unsigned int sect_size)
{
    int fd;
    int size;
    int ret;

    handle->CmsStrRno0 = 5;
    handle->CmsStrRno1 = 0;
    handle->CmsStrStatus = 1;
    if (sect_size == 0) {
        if (handle->CmsStrFileID < 0) {
            fd = sceOpen(handle->CmsStrFilename, 1);
            size = sceLseek(fd, 0, 2);
            sceClose(fd);
            sect_size = (size + 2047) / 2048;
        } else {
            sect_size = DAT_00524180[handle->CmsStrImageBank][handle->CmsStrFileID].mSect_size;
        }
    }
    ret = Cms_StrSetLoadReqData(handle->CmsLoadHandle, adr, sect_idx, sect_size);
    if (ret != 0) {
        handle->CmsLoadHandle->mReq = 1;
    }
    return ret;
}

#endif
