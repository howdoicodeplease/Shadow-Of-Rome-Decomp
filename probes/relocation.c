/* Independent probe for a linker-resolved data address. */
extern volatile unsigned int probe_external;

unsigned int probe_read_external(void)
{
    return probe_external;
}
