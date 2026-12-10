// Rpc_package_Signal  0x147880  (36 bytes)  from cpsnd_e.c
// Rpc_package_Signal.  Signals the two RPC package channels: the first call
// receives the gp-relative word at 0x4b1bd8, the second the word at 0x4b1bd4.
// Both globals live in .sdata and are built with --gp 0x4b8a70, which produces
// retail's lw a0,-28312(gp) / lw a0,-28316(gp) argument loads in the jal delay
// slots.

extern int DAT_004b1bd8 __attribute__((section(".sdata")));
extern int DAT_004b1bd4 __attribute__((section(".sdata")));

extern "C" void FUN_0010ed20(int);
extern "C" void FUN_0010ed00(int);

extern "C" void Rpc_package_Signal()
{
    FUN_0010ed20(DAT_004b1bd8);
    FUN_0010ed00(DAT_004b1bd4);
}
