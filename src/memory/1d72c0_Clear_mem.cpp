// Clear_mem (0x1d72c0, 36 bytes). The retail line table gives each of the
// three loop nops its own source line, so the original wrote them out; the
// __I_nop() intrinsic (one nop per call) is the approved spelling (README
// Exceptions 2).
void Clear_mem(unsigned int* p, unsigned int* end)
{
    do {
        *p = 0;
        __I_nop();
        p++;
        __I_nop();
        __I_nop();
    } while (end != p);
}
