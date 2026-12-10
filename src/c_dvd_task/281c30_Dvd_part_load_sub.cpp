// Recovered from c_dvd_task.cpp: Dvd_part_load_sub at 0x281c30, 472 bytes.
// Dvd_part_load_sub: Dvd_load_sub_end_check inlined

#ifndef RECOVERED_DVD_PART_LOAD_SUB_CPP
#define RECOVERED_DVD_PART_LOAD_SUB_CPP

// Dvd_part_load_sub (0x281c30): loads part of a file into memory through
// the BGM stream handle. From the DVD (mode 3) it builds the path (the
// base directory plus the file table entry, or pFn when file_id is
// negative), waits for the stream to go idle and opens it by name;
// otherwise it opens the file by id. With wait set it then pumps the CMS
// DVD loop under the semaphore until Dvd_load_sub_end_check reports done.

struct CMS_HANDLE {
    unsigned char _pad_0[2];
    signed char state;              // +0x2
};

class CMS_BGM_STREAM {
public:
    unsigned char _pad_0[4];
    CMS_HANDLE * handle;            // +0x4
    unsigned char _pad_8[2];
    union {
        unsigned char busy;         // +0xa
        short ma;                   // +0xa
    };
};

struct CMS_LOAD_HANDLE;

class classTASK {
public:
    void sleep(unsigned char);
};

extern CMS_BGM_STREAM * DAT_004b1d08 __attribute__((section(".sdata")));  // cmsd
extern char DAT_00526a10[128];                                            // Path
extern CMS_BGM_STREAM * DAT_004be2d0;
extern unsigned char DAT_00524660;
extern char ** DAT_00524140;
extern int DAT_00524658;
extern char DAT_004a02d0[];
extern classTASK DAT_004bd720;

extern "C" char * strcpy(char *, const char *);
extern "C" char * strcat(char *, const char *);
extern "C" int WaitSema(int);
extern "C" int SignalSema(int);
CMS_LOAD_HANDLE * Cms_GetLoadHandle(int, CMS_BGM_STREAM *, int, char *, int);
int CMST_ReadFile(CMS_BGM_STREAM *, unsigned char *, unsigned int, unsigned int);
void Cms_DvdMain(void);
int Cms_CloseLoadHandle(CMS_BGM_STREAM *);

inline int Dvd_load_sub_end_check(CMS_BGM_STREAM * p)
{
    int v;
    int ret = 0;
    if (p->handle == 0) {
        v = 1;
    } else {
        signed char c = p->handle->state;
        if (c < 0) {
            v = -1;
        } else {
            v = (c ^ 3) != 0;
        }
    }
    if (v == 0) {
        p->ma = 0;
        Cms_CloseLoadHandle(p);
        ret = 1;
    }
    return ret;
}

void Dvd_part_load_sub(int file_id, unsigned char * load_adr, unsigned int load_idx, unsigned int load_size, char * pFn, unsigned char wait)
{
    DAT_004b1d08 = DAT_004be2d0;
    if (DAT_00524660 == 3) {
        if (file_id >= 0) {
            strcpy(DAT_00526a10, DAT_004a02d0);
            strcat(DAT_00526a10, DAT_00524140[file_id]);
        } else {
            strcpy(DAT_00526a10, pFn);
        }
        while (DAT_004b1d08->busy) {
            DAT_004bd720.sleep(1);
        }
        if (Cms_GetLoadHandle(3, DAT_004b1d08, -1, DAT_00526a10, 0)) {
            CMST_ReadFile(DAT_004b1d08, load_adr, load_idx, load_size);
        }
    } else {
        if (Cms_GetLoadHandle(3, DAT_004b1d08, file_id, 0, 0)) {
            CMST_ReadFile(DAT_004b1d08, load_adr, load_idx, load_size);
        }
    }
    if (wait) {
        while (!Dvd_load_sub_end_check(DAT_004b1d08)) {
            WaitSema(DAT_00524658);
            Cms_DvdMain();
            SignalSema(DAT_00524658);
        }
    }
}

#endif
