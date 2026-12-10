// Recovered declarations for classADJ_SCR_MAN, from the legacy DWARF 1 records
// in SLES_529.50 (SHA-256 7d6133258ae1c5bc16ea5db98b8860045da34fcbefc5211648ad8c56525d9f10).
//
// Evidence (decomp/tools/type_layout.py against the retail ELF):
//   classADJ_SCR_MAN        record 0xd9cb4, recorded size 112
//   mVertex_min             offset 0,  array 0..3 of float
//   mVertex_max             offset 16, array 0..3 of float
//   mBase_div_rad           offset 32, array 0..3 of float
//   mEx_div_rad             offset 48, array 0..3 of float
//   mBase_div_num           offset 64, signed short
//   mEx_div_num             offset 66, signed short
//   mCheck_cnt              offset 68, unsigned integer
//   mVirtual_flag           offset 72, signed integer
//   mpSubstance_adr         offset 76, void *
//   mVirtual_floor_flag     offset 80, signed integer
//   mVirtual_floor_height   offset 84, float
//   mpModel_work_tag        offset 88, ADJ_SCR_MODEL_WORK *
//   mpModel_work_last       offset 92, ADJ_SCR_MODEL_WORK *
//   mBlow_char_group_bit    offset 96, unsigned char
//   mThrough_char_group_bit offset 97, unsigned char
//   reserved0               offset 98, array 0..1 of signed char
//   mpSca_vertex_adr        offset 100, SCA_VERTEX *
//   mpSca_poly_adr          offset 104, SCA_POLY *
//
// ADJ_SCR_MODEL_WORK, SCA_VERTEX and SCA_POLY are only reached through
// pointers by the recovered functions, so they stay forward-declared.
// Member access control is not recorded in the debug data.

class ADJ_SCR_MODEL_WORK;
class SCA_VERTEX;
class SCA_POLY;

class classADJ_SCR_MAN {
public:
    // subprogram record 0xe793b: signed integer (classADJ_SCR_MAN *),
    // DWARF PC range 0x145f00..0x145f0c, source lines 377..380.
    int model_valid_check();

    // The trailing __attribute__ is an inference, not a recorded fact: the
    // DWARF record for classADJ_SCR_MAN states size 112 while the eighteen
    // recorded members end at byte 108, and 112 is exactly the 16-byte
    // rounded value. mwccps2.exe 3.0 otherwise reports 108. The four vertex
    // arrays all start at multiples of 16, so aligning the first one leaves
    // every recorded member offset unchanged. DWARF 1 does not record
    // alignment, so which member carries it cannot be recovered.
    float mVertex_min[4] __attribute__((aligned(16)));
    float mVertex_max[4];
    float mBase_div_rad[4];
    float mEx_div_rad[4];
    short mBase_div_num;
    short mEx_div_num;
    unsigned int mCheck_cnt;
    int mVirtual_flag;
    void* mpSubstance_adr;
    int mVirtual_floor_flag;
    float mVirtual_floor_height;
    ADJ_SCR_MODEL_WORK* mpModel_work_tag;
    ADJ_SCR_MODEL_WORK* mpModel_work_last;
    unsigned char mBlow_char_group_bit;
    unsigned char mThrough_char_group_bit;
    signed char reserved0[2];
    SCA_VERTEX* mpSca_vertex_adr;
    SCA_POLY* mpSca_poly_adr;
};
