/* cms_text.cpp: start a fade-out over the given time. */

struct CMS_BGM_STREAM {
    unsigned char pad0[0x88];
    unsigned char cmd[16];
    unsigned char pad98;
    unsigned char wr;
    unsigned char count;
    unsigned char pad9b;
    unsigned short mode;
    unsigned short volume;
    unsigned short fadeDir;
    unsigned char padA2[6];
    float fadeTime;
    float fadeCur;
};

extern "C" void Cms_EnterCriticalSection(void);
extern "C" void Cms_LeaveCriticalSection(void);

extern "C" void Cms_SetFadeOut(CMS_BGM_STREAM *handle, float time)
{
    handle->fadeDir = 0;
    handle->fadeTime = time;
    handle->fadeCur = 0;
    Cms_EnterCriticalSection();
    if (handle->count < 16) {
        handle->count++;
        handle->cmd[handle->wr] = 8;
        unsigned char wr = handle->wr;
        wr++;
        handle->wr = wr;
        if (wr >= 16)
            handle->wr = 0;
    }
    Cms_LeaveCriticalSection();
}
