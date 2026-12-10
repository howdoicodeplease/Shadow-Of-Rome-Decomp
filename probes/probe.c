/* Standalone code-generation probes. These use no game data or headers. */
unsigned int probe_value(void)
{
    return 0x13579bdfu;
}

void probe_store(unsigned int *destination, unsigned int value)
{
    *destination = value;
}
