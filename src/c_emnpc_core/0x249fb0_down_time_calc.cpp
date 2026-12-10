extern unsigned char DAT_004b1abc[] __attribute__((section(".sdata")));
class classEMNPC_CORE {
public:
    short down_time_calc(short time);
};

short classEMNPC_CORE::down_time_calc(short time)
{
  return (short)((int)((int)time * (unsigned int)(unsigned char)DAT_004b1abc[*(unsigned char*)0x4be304]) / 100);
}
