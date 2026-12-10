/* Standalone probe for an aggregate returned through caller-provided storage. */
struct ProbeAggregate {
    unsigned int seed;
    unsigned int mixed;
    float scaled;
    unsigned int shifted;
    unsigned int checksum;
};

struct ProbeAggregate probe_aggregate(unsigned int seed, float weight)
{
    struct ProbeAggregate result;
    result.seed = seed;
    result.mixed = seed ^ 0x6bu;
    result.scaled = weight * 7.0f;
    result.shifted = seed + 29u;
    result.checksum = result.mixed + result.shifted;
    return result;
}
