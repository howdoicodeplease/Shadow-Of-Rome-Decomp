#ifndef RECOVERED_C_EM_CTRLCODE_DATA_TABLE_HEAD_ADR_GET_CPP
#define RECOVERED_C_EM_CTRLCODE_DATA_TABLE_HEAD_ADR_GET_CPP

// Recovered from c_em_ctrlcode.cpp: classEM_CTRLCODE::data_table_head_adr_get
// at 0x22d820, 176 bytes.  Resolves a code-table pointer from
// mpEmc_code_adr[3] when prog_id is -1, or from
// info_search_by_prog_id(prog_id)->pCode_adr[3] otherwise, then reads the
// count word and scans count 16-byte EMC_DATA_TABLE_HEAD entries for a
// matching u16 id.
//
// The scan is `if (table_num-- != 0) { do { ... } while (table_num-- != 0); }`.
// The post-decrement test is what puts the countdown `addiu a0,a0,-1` in the
// precheck's beqz delay and the `move v1,a0` copy before the branch; the
// equivalent `if (table_num != 0) { table_num--; ... }` branches on a0
// directly and loses eight bytes.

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
                                                 unsigned int table_id);
};

EMC_DATA_TABLE_HEAD *classEM_CTRLCODE::data_table_head_adr_get(
    unsigned int prog_id, unsigned int table_id)
{
    unsigned char *p;
    if (prog_id == (unsigned int)-1) {
        p = mpEmc_code_adr[3];
    } else {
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

#endif
