#ifndef RECOVERED_C_EM_CTRLCODE_CODE_ADR_GET_CPP
#define RECOVERED_C_EM_CTRLCODE_CODE_ADR_GET_CPP

// Recovered from c_em_ctrlcode.cpp: classEM_CTRLCODE::code_adr_get at
// 0x2318b0, 136 bytes.  Looks up an EMC_INFO through the global
// classEM_CTRLCODE_MAN at 0x523bd0: type != 0 uses info_search_by_prog_id,
// type == 0 uses info_search_by_file_id.  On success it copies the four
// words at info+0x14..0x20 into this+0x14..0x20 and returns 1; otherwise 0.
// The manager global is passed as a symbol so the call's this argument is
// materialised with lui/addiu.

class EMC_INFO;

class classEM_CTRLCODE_MAN {
public:
    EMC_INFO *info_search_by_prog_id(unsigned int);
    EMC_INFO *info_search_by_file_id(unsigned int);
};

extern classEM_CTRLCODE_MAN DAT_00523bd0;

class EMC_INFO {
public:
    char pad0[0x14];
    int m14;
    int m18;
    int m1c;
    int m20;
};

class classEM_CTRLCODE {
public:
    char pad0[0x14];
    int m14;
    int m18;
    int m1c;
    int m20;

    int code_adr_get(unsigned int type, unsigned int id);
};

int classEM_CTRLCODE::code_adr_get(unsigned int type, unsigned int id)
{
    EMC_INFO *pInfo;
    if (type != 0)
        pInfo = DAT_00523bd0.info_search_by_prog_id(id);
    else
        pInfo = DAT_00523bd0.info_search_by_file_id(id);
    if (pInfo == 0)
        return 0;
    m14 = pInfo->m14;
    m18 = pInfo->m18;
    m1c = pInfo->m1c;
    m20 = pInfo->m20;
    return 1;
}

#endif
