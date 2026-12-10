// init  0x23dfd0  (72 bytes)  from c_motion_quaternion.cpp
// classMOTION_QUATERNION::init.  For any id other than 255, stores the id at
// 0x3c and caches the motion info pointer from the classMDR_MAN object at
// 0x4b1bf8 at 0x38; the base motion init always runs.
//
// The classMDR_MAN object is gp-relative, so it must be declared
// `__attribute__((section(".sdata")))` and built with `--gp 0x4b8a70`; taking
// its address (`&DAT_004b1bf8`) produces retail's `addiu a0,gp,-28280`.

class classMOTION_QUATERNION {
public:
    char pad0[0x38];
    int m38;
    unsigned char m3c;

    void init(unsigned char id_no);
};

extern unsigned char DAT_004b1bf8 __attribute__((section(".sdata")));
extern "C" int info_get_mot__12classMDR_MANFUc(void *, unsigned char);
extern "C" void base_init__16classMOTION_BASEFv(void *);

void classMOTION_QUATERNION::init(unsigned char id_no)
{
    if (id_no != 255) {
        m3c = id_no;
        m38 = info_get_mot__12classMDR_MANFUc(&DAT_004b1bf8, id_no);
    }
    base_init__16classMOTION_BASEFv(this);
}
