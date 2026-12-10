// Recovered from c_resource.cpp: area_data_load at 0x13bbc0, 356 bytes.
// clean C; area_prog_tbl lookup in a static inline (int no, i = 0 initialiser)

// classRESOURCE::area_data_load at 0x13bbc0 (c_resource.cpp)
// Looks up the area file for area_no (380 when the table has none), sorts the
// free-memory manager for it and loads it, loads file 597 for the PAL 50 Hz
// mode, and sets the area program from area_prog_tbl when none is set yet.

#ifndef RECOVERED_AREA_DATA_LOAD_CPP
#define RECOVERED_AREA_DATA_LOAD_CPP

class classAREA;

class classFREE_MAN {
public:
    void free_man_sort(unsigned char *pBuf, unsigned int file_id, unsigned short a, unsigned short b);
};

struct AREA_FILE_TBL {
    int no;
    int file_id;
};

struct AREA_PROG_TBL {
    short no;
    short sub;
    void (*func)(classAREA *, int);
};

class classRESOURCE {
public:
    unsigned char _pad_0[8];
    void (*mpArea_prog)(classAREA *, int);
    void area_data_load(unsigned int area_no);
    void resource_set(int no, unsigned char type, char *name);
};

extern AREA_FILE_TBL DAT_004603b0[];
extern AREA_PROG_TBL area_prog_tbl[];
extern classFREE_MAN DAT_00551140;
extern unsigned char *DAT_004ecd44;
extern unsigned char DAT_00551402;
extern unsigned short DAT_00507eca;
extern unsigned short DAT_004be2e8;

static inline void prog_set(classRESOURCE *pRes, int no)
{
    int i = 0;

    if (pRes->mpArea_prog == 0) {
        for (; area_prog_tbl[i].no >= 0; i++) {
            if (no == area_prog_tbl[i].no) {
                if (area_prog_tbl[i].sub < 0)
                    pRes->mpArea_prog = area_prog_tbl[i].func;
                break;
            }
        }
    }
}

void classRESOURCE::area_data_load(unsigned int area_no)
{
    int sel_file_id;
    int i;

    sel_file_id = -1;
    for (i = 0; DAT_004603b0[i].no >= 0; i++) {
        if ((unsigned short)area_no == DAT_004603b0[i].no) {
            sel_file_id = DAT_004603b0[i].file_id;
            break;
        }
    }
    if (sel_file_id < 0)
        sel_file_id = 380;
    DAT_00551140.free_man_sort(DAT_004ecd44, sel_file_id, 0, 1);
    resource_set(sel_file_id, 2, 0);
    if (DAT_00551402 == 2 && DAT_00507eca != 0)
        resource_set(597, 2, 0);
    prog_set(this, DAT_004be2e8);
}

#endif
