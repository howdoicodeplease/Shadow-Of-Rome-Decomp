/* Standalone probe for optimisation of a fixed-trip loop. */
unsigned int probe_fixed_sum(const unsigned int *samples)
{
    unsigned int total = 0;
    unsigned int index;

    for (index = 0; index < 8; ++index) {
        total += samples[index];
    }
    return total;
}
