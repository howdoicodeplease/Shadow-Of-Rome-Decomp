extern unsigned char DAT_004b1ac8[] __attribute__((section(".sdata")));
class classSALVO_CHECK {
public:
    short chain_timer_max_get();
};

short classSALVO_CHECK::chain_timer_max_get()
{
  return (short)(((unsigned char)DAT_004b1ac8[*(unsigned char*)0x4be304] * 300) / 100);
}
