// Recovered declarations for classPRINT, from the legacy DWARF 1 records in
// SLES_529.50 (SHA-256 7d6133258ae1c5bc16ea5db98b8860045da34fcbefc5211648ad8c56525d9f10).
//
// Evidence (all read with decomp/tools/type_layout.py against the retail ELF):
//   classPRINT        record 0x6e667, recorded size 4176
//   PRINT_WK          record 0x6e6d5, recorded size 4160
//   mMoji             byte offset 0,   type PRINT_WK
//   mPrint_cnt        byte offset 4160, unsigned char
//   Moji_buff         offset 0,    array 0..4095 of unsigned char
//   pBuff_ptr         offset 4096, unsigned char *
//   pSprt_S_keep      offset 4100, SPRT_UV *
//   pTex_handle       offset 4104, array 0..5 of classTEX_HANDLE *
//   Locate_x          offset 4128, signed short
//   Locate_y          offset 4130, signed short
//   Locate_base_x     offset 4132, signed short
//   Locate_base_y     offset 4134, signed short
//   Tex_tbl_no        offset 4136, unsigned char
//   Set_page_no       offset 4137, unsigned char
//   Disp_page_no      offset 4138, unsigned char
//
// Not recorded in the debug data, and therefore not reconstructed here:
// member access control, base classes (none recorded), out-of-line declarations,
// and the definitions of SPRT_UV and classTEX_HANDLE, which this header only
// forward-declares because the recovered functions never dereference them.

class SPRT_UV;
class classTEX_HANDLE;

class PRINT_WK {
public:
    // Two layout inferences, neither of which DWARF 1 can record:
    //
    // 1. The trailing __attribute__ forces the 16-byte alignment implied by
    //    the recorded sizes. mwccps2.exe 3.0 otherwise rounds PRINT_WK to
    //    4140 and classPRINT to 4144.
    // 2. The recorded member list ends at byte 4139, yet PRINT_WK is
    //    recorded as 4160 bytes and classPRINT's mPrint_cnt sits at 4160,
    //    which retail code at 0x13cfec and 0x13d0b0 loads and stores
    //    directly. Sixteen bytes past the 16-byte rounding are therefore
    //    real but unaccounted for by any recorded member: the sibling chain
    //    of the DWARF record contains exactly eleven members and no skipped
    //    bytes. reserved[] reproduces the recorded size; it is a layout
    //    device, not recovered source.
    unsigned char Moji_buff[4096] __attribute__((aligned(16)));
    unsigned char* pBuff_ptr;
    SPRT_UV* pSprt_S_keep;
    classTEX_HANDLE* pTex_handle[6];
    short Locate_x;
    short Locate_y;
    short Locate_base_x;
    short Locate_base_y;
    unsigned char Tex_tbl_no;
    unsigned char Set_page_no;
    unsigned char Disp_page_no;
    unsigned char reserved[16];
};

class classPRINT {
public:
    // subprogram record 0x731a6: void (classPRINT *, unsigned char),
    // DWARF PC range 0x13d0c0..0x13d0c8, source line 83.
    void set_draw_page(unsigned char page);

    PRINT_WK mMoji;
    unsigned char mPrint_cnt;
};
