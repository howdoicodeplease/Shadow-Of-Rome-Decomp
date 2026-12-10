int Wep_break_able_check(unsigned long equip_flag)
{
  if ((*(unsigned int*)0x4be564 & 0x80) != 0) {
    return (int)((equip_flag & 0x3000000000UL) == 0);
  }
  return (int)((equip_flag & 0x1000000000UL) == 0);
}
