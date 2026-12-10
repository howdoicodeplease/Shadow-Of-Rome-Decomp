// main  0x133670  (76 B)  from main.cpp
// func_1002a0(); DAT_004b1ba0 = *(signed char*)0x427507 - 48; then
// func_1e9430(&DAT_004ea140), func_1e9eb0(&DAT_004ea140), func_100290().
// The 0x4ea140 symbol form yields retail's lui 0x4f / addiu -0x5ec0, and the
// .sdata byte gives the gp-relative store.  Verified byte-exact.

extern unsigned char DAT_004ea140;
extern signed char DAT_004b1ba0 __attribute__((section(".sdata")));
extern "C" void func_1002a0();
extern "C" void func_1e9430(void *);
extern "C" void func_1e9eb0(void *);
extern "C" void func_100290();

extern "C" void main()
{
    func_1002a0();
    DAT_004b1ba0 = *(signed char *)0x427507 - 48;
    func_1e9430((void *)&DAT_004ea140);
    func_1e9eb0((void *)&DAT_004ea140);
    func_100290();
}
