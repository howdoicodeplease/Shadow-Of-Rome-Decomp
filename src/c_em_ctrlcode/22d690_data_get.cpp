#ifndef RECOVERED_C_EM_CTRLCODE_DATA_GET_CPP
#define RECOVERED_C_EM_CTRLCODE_DATA_GET_CPP

// Recovered from c_em_ctrlcode.cpp: classEM_CTRLCODE::data_get at
// 0x22d690, 392 bytes.  Resolves the code data base from
// mpEmc_code_adr[3] when prog_id is -1, or from
// info_search_by_prog_id(prog_id)->pCode_adr[3] otherwise, zeros the result
// when either that pointer or the table entry is missing, bounds-checks
// data_id against the entry's size (+4), then returns the entry's data byte
// (entry->type (+2) == 0) or signed short at base + entry->offset (+8) +
// data_id.
//
// The table scan is data_table_head_adr_get(prog_id, table_id) inlined:
// define the helper in-class so MWCC inlines it and does not emit a
// separate out-of-line copy (an out-of-line definition is placed first and
// shifts data_get).  After the type test the pointer is advanced in place:
// `pData += data_id; return *pData;` and
// `pData += data_id * 2; return *(short *)pData;`.  Writing the loads as
// `pData[data_id]` instead expands to a fresh address register, and moving
// the pData initialisation below the size check loses the hoisted
// offset load and the `addu v1,s0,v1` that fills the bnez delay.

struct EMC_DATA_TABLE_HEAD {
    unsigned short id;
    short type;
    int size;
    int offset;
    char reserved[4];
};

struct EMC_INFO {
    char pad0[0x14];
    unsigned char *pCode_adr[4];
};

class classEM_CTRLCODE_MAN {
public:
    EMC_INFO *info_search_by_prog_id(unsigned int);
};

extern classEM_CTRLCODE_MAN DAT_00523bd0;

class classEM_CTRLCODE {
public:
    char pad0[0x14];
    unsigned char *mpEmc_code_adr[4];

    EMC_DATA_TABLE_HEAD *data_table_head_adr_get(unsigned int prog_id,
                                                 unsigned int table_id)
    {
        unsigned char *p;
        if (prog_id == (unsigned int)-1)
            p = mpEmc_code_adr[3];
        else {
            EMC_INFO *pInfo = DAT_00523bd0.info_search_by_prog_id(prog_id);
            if (pInfo != 0)
                p = pInfo->pCode_adr[3];
            else
                p = 0;
        }
        if (p == 0)
            return 0;
        int table_num = *(int *)p;
        EMC_DATA_TABLE_HEAD *pHead = (EMC_DATA_TABLE_HEAD *)(p + 4);
        if (table_num-- != 0) {
            do {
                if (pHead->id == table_id)
                    return pHead;
                pHead++;
            } while (table_num-- != 0);
        }
        return 0;
    }

    int data_get(unsigned int prog_id, unsigned int table_id, int data_id);
};

int classEM_CTRLCODE::data_get(unsigned int prog_id, unsigned int table_id,
                               int data_id)
{
    unsigned char *pDat_adr;
    if (prog_id == (unsigned int)-1)
        pDat_adr = mpEmc_code_adr[3];
    else {
        EMC_INFO *pInfo = DAT_00523bd0.info_search_by_prog_id(prog_id);
        if (pInfo != 0)
            pDat_adr = pInfo->pCode_adr[3];
        else
            pDat_adr = 0;
    }
    if (pDat_adr == 0)
        return 0;
    EMC_DATA_TABLE_HEAD *pHead = data_table_head_adr_get(prog_id, table_id);
    if (pHead == 0)
        return 0;
    unsigned char *pData = pDat_adr + pHead->offset;
    if (data_id >= pHead->size)
        return 0;
    if (pHead->type == 0) {
        pData += data_id;
        return *pData;
    }
    pData += data_id * 2;
    return *(short *)pData;
}

#endif
