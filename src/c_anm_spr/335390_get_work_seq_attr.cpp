typedef struct work_no work_no;

struct WORK_ENTRY2 {
    unsigned char flag;
    char pad[0x17];
    unsigned int rgba;
    char pad2[0x1c];
    int* ptr;
};

struct WORK_ARRAY2 {
    char pad[0x82c];
    WORK_ENTRY2 entries[32];
};

class classANM_SPR {
public:
    int get_work_seq_attr(int work_no);
};

int classANM_SPR::get_work_seq_attr(int work_no)
{
    WORK_ARRAY2* arr = (WORK_ARRAY2*)this;
    int iVar1 = -1;

    if ((work_no < 0x20) && (arr->entries[work_no].flag != 0)) {
        iVar1 = (int)((*(unsigned char *)((char *)arr->entries[work_no].ptr + 3) >> 4) & 0xf);
    }
    return iVar1;
}
