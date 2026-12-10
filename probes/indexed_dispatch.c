/* Standalone probe for bounds checking and indexed function-pointer calls. */
typedef unsigned int (*ProbeOperation)(unsigned int);

static unsigned int add_bias(unsigned int value)
{
    return value + 17u;
}

static unsigned int mix_bits(unsigned int value)
{
    return (value >> 3) ^ 0x91u;
}

static unsigned int triple(unsigned int value)
{
    return value * 3u;
}

ProbeOperation const probe_operations[] = {add_bias, mix_bits, triple};

unsigned int probe_indexed(unsigned int index, unsigned int value)
{
    if (index >= sizeof(probe_operations) / sizeof(probe_operations[0])) {
        return 0;
    }
    return probe_operations[index](value) + 1u;
}
