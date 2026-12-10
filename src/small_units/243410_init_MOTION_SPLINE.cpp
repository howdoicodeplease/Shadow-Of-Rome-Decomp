// init MOTION_SPLINE  0x243410  (188 B)  from motion_spline.cpp
// If c != 255, stores c at +0x3c and info_get_mot(c) into +0x38; then base_init.
// Zeroes 0x1c0..0x1e0, sets 150.0f/100.0f/-100.0f at 0x1e4/0x1ec/0x1e8 (that
// order matters for register allocation), and initializes 0x1f4..0x1fb.
// Verified byte-exact.

extern unsigned char DAT_004b1bf8 __attribute__((section(".sdata")));
extern "C" void *info_get_mot__12classMDR_MANFUc(void *, unsigned char);
extern "C" void base_init__16classMOTION_BASEFv(void *);

class classMOTION_SPLINE {
public:
    void init(unsigned char, unsigned char, unsigned char);
};

void classMOTION_SPLINE::init(unsigned char a, unsigned char b,
                              unsigned char c)
{
    if (c != 255) {
        *(unsigned char *)((char *)this + 0x3c) = c;
        *(void **)((char *)this + 0x38) =
            info_get_mot__12classMDR_MANFUc(&DAT_004b1bf8, c);
    }
    base_init__16classMOTION_BASEFv(this);
    *(unsigned long long *)((char *)this + 0x1c0) = 0;
    *(unsigned long long *)((char *)this + 0x1c8) = 0;
    *(int *)((char *)this + 0x1d0) = 0;
    *(int *)((char *)this + 0x1d4) = 0;
    *(int *)((char *)this + 0x1d8) = 0;
    *(int *)((char *)this + 0x1dc) = 0;
    *(int *)((char *)this + 0x1e0) = 0;
    *(float *)((char *)this + 0x1e4) = 150.0f;
    *(float *)((char *)this + 0x1ec) = 100.0f;
    *(float *)((char *)this + 0x1e8) = -100.0f;
    *(int *)((char *)this + 0x1f0) = 0;
    *(unsigned char *)((char *)this + 0x1f4) = a;
    *(unsigned char *)((char *)this + 0x1f5) = b;
    *(unsigned char *)((char *)this + 0x1f6) = 0;
    *(signed char *)((char *)this + 0x1f7) = -1;
    *(signed char *)((char *)this + 0x1f8) = -1;
    *(signed char *)((char *)this + 0x1f9) = -1;
    *(signed char *)((char *)this + 0x1fa) = -1;
    *(signed char *)((char *)this + 0x1fb) = -1;
}
