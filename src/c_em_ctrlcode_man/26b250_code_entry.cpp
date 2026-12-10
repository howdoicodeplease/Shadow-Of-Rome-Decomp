// Recovered from c_em_ctrlcode_man.cpp: code_entry at 0x26b250, 532 bytes.
// code_entry: info_search_by_file_id inline; file id expression written twice (CSE) instead of a local

#ifndef RECOVERED_CODE_ENTRY_CPP
#define RECOVERED_CODE_ENTRY_CPP

// classEM_CTRLCODE_MAN::code_entry (0x26b250): registers an enemy control
// code file, copying its body into a heap block and linking the info record
// into the world or local list. Returns 0 if the file is already registered.

extern "C" void *memcpy(void *, const void *, unsigned int);

class classHEAP {
public:
    void *malloc(unsigned int, int);
};

class EMC_INFO {
public:
    EMC_INFO *pNext;
    unsigned int file_id;
    unsigned int program_id;
    int entry_type;
    unsigned char *pCode_buff_adr;
    unsigned char *(pCode_adr[4]);
};

class EMC_FILE_HEAD {
public:
    unsigned int emc_version;
    unsigned int filesize;
    unsigned int program_id;
    signed char category_num;
    signed char reserved[3];
};

class EMC_CATEGORY_OFFSET {
public:
    unsigned int offset[4];
};

class classEM_CTRLCODE_MAN {
public:
    EMC_INFO *mpEmc_info_world;
    EMC_INFO *mpEmc_info_local;
    EMC_INFO *mpEmc_info_last_world;
    EMC_INFO *mpEmc_info_last_local;

    EMC_INFO *info_search_by_file_id(unsigned int file_id)
    {
        EMC_INFO *pInfo;
        int env;

        for (env = 0; env < 2; env++) {
            pInfo = (&mpEmc_info_world)[env];
            while (pInfo != 0) {
                if (pInfo->file_id == file_id) {
                    return pInfo;
                }
                pInfo = pInfo->pNext;
            }
        }
        return 0;
    }

    EMC_INFO *code_entry(signed char *, int, int, int, int);
};

extern classHEAP DAT_004bd6c0;
extern classHEAP DAT_004bd6f0;

EMC_INFO *classEM_CTRLCODE_MAN::code_entry(signed char *pFile, int grp, int id, int type, int entry_type)
{
    EMC_INFO *pInfo;
    EMC_FILE_HEAD *pHead;
    EMC_CATEGORY_OFFSET *pOffset_head;
    unsigned char *pCode;
    int i;
    int size;

    if (info_search_by_file_id((grp << 16) | (id << 8) | type) != 0) {
        return 0;
    }

    if (entry_type != 0) {
        pInfo = (EMC_INFO *)DAT_004bd6c0.malloc(sizeof(EMC_INFO), 16);
    } else {
        pInfo = (EMC_INFO *)DAT_004bd6f0.malloc(sizeof(EMC_INFO), 16);
    }
    if (pInfo == 0) {
        return 0;
    }

    pHead = (EMC_FILE_HEAD *)pFile;
    pOffset_head = (EMC_CATEGORY_OFFSET *)(pHead + 1);
    pCode = (unsigned char *)(pOffset_head + 1);
    pInfo->pNext = 0;
    pInfo->file_id = (grp << 16) | (id << 8) | type;
    pInfo->program_id = pHead->program_id;
    pInfo->entry_type = entry_type;
    size = pHead->filesize - 32;
    if (entry_type == 0) {
        pInfo->pCode_buff_adr = (unsigned char *)DAT_004bd6f0.malloc(size, 16);
    } else {
        pInfo->pCode_buff_adr = (unsigned char *)DAT_004bd6c0.malloc(size, 16);
    }
    if (pInfo->pCode_buff_adr == 0) {
        return 0;
    }

    memcpy(pInfo->pCode_buff_adr, pCode, size);
    for (i = 0; i < 4; i++) {
        if (pOffset_head->offset[i] != 0) {
            pInfo->pCode_adr[i] = pInfo->pCode_buff_adr + (pOffset_head->offset[i] - 32);
        } else {
            pInfo->pCode_adr[i] = 0;
        }
    }

    if ((&mpEmc_info_world)[entry_type] == 0) {
        (&mpEmc_info_world)[entry_type] = pInfo;
    } else {
        (&mpEmc_info_last_world)[entry_type]->pNext = pInfo;
    }
    (&mpEmc_info_last_world)[entry_type] = pInfo;
    return pInfo;
}

#endif
