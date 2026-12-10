/* cms_text.cpp: queue pause (6) or resume (7) depending on the switch. */

struct CMS_BGM_STREAM {
    unsigned char pad0[0x88];
    unsigned char cmd[16];
    unsigned char pad98;
    unsigned char wr;
    unsigned char count;
    unsigned char pad9b;
    unsigned short mode;
    unsigned short volume;
};

extern "C" void Cms_EnterCriticalSection(void);
extern "C" void Cms_LeaveCriticalSection(void);

extern "C" void Cms_Pause(CMS_BGM_STREAM *handle, int sw)
{
    if (sw) {
        Cms_EnterCriticalSection();
        if (handle->count < 16) {
            handle->count++;
            handle->cmd[handle->wr] = 6;
            unsigned char wr = handle->wr;
            wr++;
            handle->wr = wr;
            if (wr >= 16) {
                handle->wr = 0;
            }
        }
        Cms_LeaveCriticalSection();
    }
    else {
        Cms_EnterCriticalSection();
        if (handle->count < 16) {
            handle->count++;
            handle->cmd[handle->wr] = 7;
            unsigned char wr = handle->wr;
            wr++;
            handle->wr = wr;
            if (wr >= 16)
                handle->wr = 0;
        }
        Cms_LeaveCriticalSection();
    }
}
