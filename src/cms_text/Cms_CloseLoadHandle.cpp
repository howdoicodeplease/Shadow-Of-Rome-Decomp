/* cms_text.cpp: release a finished BGM stream load handle. */

struct CMS_LOAD_HANDLE {
    unsigned char pad[2];
    signed char state;
};

struct CMS_BGM_STREAM {
    unsigned char pad[4];
    CMS_LOAD_HANDLE *mpLoad;
};

extern int CmsStrLoadHandleStackCnt __attribute__((section(".sdata")));

extern "C" int Cms_CloseLoadHandle(CMS_BGM_STREAM *pStr)
{
    CMS_LOAD_HANDLE *pHandle = pStr->mpLoad;
    if (pHandle->state != 3)
        return 0;
    pStr->mpLoad = 0;
    pHandle->state = 0;
    ((CMS_LOAD_HANDLE **)0x525DD0)[CmsStrLoadHandleStackCnt] = pHandle;
    CmsStrLoadHandleStackCnt++;
    return 1;
}
