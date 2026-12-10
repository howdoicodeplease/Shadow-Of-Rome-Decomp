// Recovered from c_resource.cpp: resource_set at 0x13b370, 1536 bytes.
// resource_set: chained assignments, uint global top address, statement order for header sizes

// Recovered from c_resource.cpp: resource_set at 0x13b370, 1536 bytes.
// classRESOURCE::resource_set: load a link file in 256 KB sections, decode each entry and register it

#ifndef RECOVERED_RESOURCE_SET_CPP
#define RECOVERED_RESOURCE_SET_CPP

class classFREE_MAN;
class classHEAP;

class FILE_LINK_HEADER {
public:
    unsigned char Id[4];
    unsigned char File_num;
    unsigned char _pad[3];
};

class FILE_LINK_INFO {
public:
    unsigned char Link_type;
    unsigned char Group;
    unsigned char Id;
    unsigned char Type;
    unsigned int Ofs;
    unsigned int Size;
    unsigned int Custom32;
};

class classRESOURCE {
public:
    unsigned char _pad_0[14];
    unsigned short mSys_num;       // +0xe
    unsigned char *mSys_adr;       // +0x10
    FILE_LINK_INFO *mSys_info;     // +0x14
    unsigned char _pad_18[2];
    unsigned short mArea_num;      // +0x1a
    unsigned char *mArea_adr;      // +0x1c
    FILE_LINK_INFO *mArea_info;    // +0x20
    void resource_set(int file_id, unsigned char res_id, char *pFn);
};

extern classHEAP DAT_004bd6c0;
extern classFREE_MAN DAT_00551140;
extern unsigned int DAT_004ecd44;

extern "C" {
unsigned int *malloc(classHEAP *, unsigned int, int);
void free(classHEAP *, void *);
unsigned char *get_free_adrs(classFREE_MAN *, int);
signed char get_free_status(classFREE_MAN *, int);
signed char set_free_status(classFREE_MAN *, int);
unsigned int get_free_size(classFREE_MAN *, int);
int overwrite_check(classFREE_MAN *, unsigned char *);
void Dvd_part_load_sub(int, unsigned char *, unsigned int, unsigned int, char *, unsigned char);
void *FUN_00125ba0(void *, const void *, unsigned int);
unsigned int CPK_get_type(void *);
unsigned int CPK_open_partial_decode(void *);
unsigned int CPK_get_original_size(void *);
unsigned int CPK_read_partial_decode(void *, void *, unsigned int);
unsigned int CPK_close_partial_decode(void);
unsigned char *resource_set_core(classRESOURCE *, unsigned char *, FILE_LINK_INFO *);
}

void classRESOURCE::resource_set(int file_id, unsigned char res_id, char *pFn)
{
    unsigned char *heap_adr;
    unsigned int load_remain_size;
    unsigned int size;
    int file_remain_size;
    unsigned int sect_idx;
    FILE_LINK_INFO *heap_info;
    unsigned char *hdtmp;
    unsigned char *pBuf;
    unsigned char *pStack;
    FILE_LINK_HEADER file_head;
    FILE_LINK_INFO *pFile_info;
    unsigned int result;
    unsigned int decode_size;
    unsigned int cpk_head_size;
    unsigned int cpk_size;
    int i;

    sect_idx = 0;
    heap_adr = hdtmp = (unsigned char *)malloc(&DAT_004bd6c0, 0x40000, 64);
    if ((pStack = get_free_adrs(&DAT_00551140, file_id)) != 0 && get_free_status(&DAT_00551140, file_id) == 0) {
        set_free_status(&DAT_00551140, file_id);
        Dvd_part_load_sub(file_id, pStack, 0, get_free_size(&DAT_00551140, file_id) >> 11, pFn, 1);
    }
    if (pStack != 0) {
        FUN_00125ba0(heap_adr, pStack, 0x40000);
        pStack += 0x40000;
    } else {
        Dvd_part_load_sub(file_id, heap_adr, 0, 128, pFn, 1);
    }
    FUN_00125ba0(&file_head, hdtmp, 8);
    hdtmp += 8;
    pFile_info = heap_info = (FILE_LINK_INFO *)malloc(&DAT_004bd6c0, file_head.File_num * 16, 16);
    FUN_00125ba0(pFile_info, hdtmp, file_head.File_num * 16);
    hdtmp += file_head.File_num * 16;
    load_remain_size = 0x40000 - 8 - file_head.File_num * 16;
    load_remain_size &= ~15;
    hdtmp = (unsigned char *)(((unsigned int)hdtmp + 15) & ~15);
    if (res_id == 0) {
        pBuf = mSys_adr;
    } else if (res_id == 1) {
        pBuf = mArea_adr;
    } else {
        pBuf = (unsigned char *)DAT_004ecd44;
    }
    pBuf = (unsigned char *)(((unsigned int)pBuf + 63) & ~63);
    for (i = file_head.File_num; i > 0; i--, pFile_info++) {
        pBuf = (unsigned char *)(((unsigned int)pBuf + 63) & ~63);
        result = CPK_get_type(hdtmp);
        if (result == 0) {
            CPK_open_partial_decode(hdtmp);
            cpk_size = CPK_get_original_size(hdtmp);
            decode_size = 0;
            cpk_head_size = 16;
            hdtmp += 16;
        }
        file_remain_size = pFile_info->Size;
        do {
            size = (load_remain_size < file_remain_size) ? load_remain_size : file_remain_size;
            if (result == 0) {
                decode_size += CPK_read_partial_decode(hdtmp, pBuf + decode_size, size - cpk_head_size);
                overwrite_check(&DAT_00551140, pBuf + decode_size);
            } else {
                FUN_00125ba0(pBuf + pFile_info->Size - file_remain_size, hdtmp, size);
                overwrite_check(&DAT_00551140, pBuf + pFile_info->Size - file_remain_size + size);
            }
            load_remain_size -= size;
            file_remain_size -= size;
            if (load_remain_size == 0) {
                sect_idx += 128;
                size = 0;
                hdtmp = heap_adr;
                load_remain_size = 0x40000;
                if (pStack != 0) {
                    FUN_00125ba0(hdtmp, pStack, load_remain_size);
                    pStack += load_remain_size;
                } else {
                    Dvd_part_load_sub(file_id, hdtmp, sect_idx, 128, pFn, 1);
                }
                cpk_head_size = 0;
            }
        } while (file_remain_size > 0);
        hdtmp += (size + 15) & ~15;
        if (result == 0) {
            CPK_close_partial_decode();
            pFile_info->Size = cpk_size;
            hdtmp -= cpk_head_size;
        }
        if (res_id == 0) {
            mSys_adr = pBuf;
        }
        if (res_id == 1) {
            mArea_adr = pBuf;
        }
        pBuf = resource_set_core(this, pBuf, pFile_info);
        if (res_id == 0 && mSys_adr != pBuf) {
            mSys_info[mSys_num].Link_type = pFile_info->Link_type;
            mSys_info[mSys_num].Group = pFile_info->Group;
            mSys_info[mSys_num].Id = pFile_info->Id;
            mSys_info[mSys_num].Type = pFile_info->Type;
            mSys_info[mSys_num].Ofs = (unsigned int)(pBuf - pFile_info->Size - 0xd40000);
            mSys_info[mSys_num].Size = pFile_info->Size;
            mSys_info[mSys_num].Custom32 = pFile_info->Custom32;
            mSys_num++;
        }
        if (res_id == 1 && mArea_adr != pBuf) {
            mArea_info[mArea_num].Link_type = pFile_info->Link_type;
            mArea_info[mArea_num].Group = pFile_info->Group;
            mArea_info[mArea_num].Id = pFile_info->Id;
            mArea_info[mArea_num].Type = pFile_info->Type;
            mArea_info[mArea_num].Ofs = (unsigned int)(pBuf - pFile_info->Size - 0xdb0000);
            mArea_info[mArea_num].Size = pFile_info->Size;
            mSys_info[mSys_num].Custom32 = pFile_info->Custom32;
            mArea_num++;
        }
    }
    free(&DAT_004bd6c0, heap_adr);
    free(&DAT_004bd6c0, heap_info);
    if (res_id == 2) {
        DAT_004ecd44 = (unsigned int)pBuf;
        overwrite_check(&DAT_00551140, (unsigned char *)DAT_004ecd44);
    }
}

#endif
