/* cms_text.cpp: queue file-open (1) and start (2) commands for a BGM file. */

struct CMS_BGM_STREAM {
    unsigned char pad10[0x10];
    unsigned char bank;        /* 0x10 */
    unsigned char pad11[0x77];
    unsigned char cmd[16];     /* 0x88 */
    unsigned char pad98;
    unsigned char wr;          /* 0x99 */
    unsigned char count;       /* 0x9a */
    unsigned char pad9b;
    unsigned short mode;       /* 0x9c */
    unsigned short volume;     /* 0x9e */
    unsigned short fadeDir;    /* 0xa0 */
    unsigned char padA2[2];
    unsigned int fileId;       /* 0xa4 */
    unsigned char padA8[0x32];
    unsigned short audio;      /* 0xda */
};

extern "C" void Cms_EnterCriticalSection(void);
extern "C" void Cms_LeaveCriticalSection(void);

extern "C" void Cms_BgmStartFileID(CMS_BGM_STREAM *handle, int file_id,
                                   unsigned char bank, unsigned short audio)
{
    handle->bank = bank;
    handle->fileId = file_id;
    handle->audio = audio;
    Cms_EnterCriticalSection();
    if (handle->count < 16) {
        handle->count++;
        handle->cmd[handle->wr] = 1;
        unsigned char wr = handle->wr;
        wr++;
        handle->wr = wr;
        if (wr >= 16)
            handle->wr = 0;
    }
    Cms_LeaveCriticalSection();
    Cms_EnterCriticalSection();
    if (handle->count < 16) {
        handle->count++;
        handle->cmd[handle->wr] = 2;
        unsigned char wr = handle->wr;
        wr++;
        handle->wr = wr;
        if (wr >= 16)
            handle->wr = 0;
    }
    Cms_LeaveCriticalSection();
}
