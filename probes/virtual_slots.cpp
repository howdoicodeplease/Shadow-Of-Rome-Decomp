/* Standalone probe for two later virtual slots. */
class ProbeSlots {
public:
    virtual unsigned int first(unsigned int value) = 0;
    virtual unsigned int second(unsigned int value) = 0;
    virtual unsigned int third(unsigned int value) = 0;
};

unsigned int probe_second(ProbeSlots &object, unsigned int value)
{
    return object.second(value) ^ 0x39u;
}

unsigned int probe_third(ProbeSlots &object, unsigned int value)
{
    return object.third(value) + 0x17u;
}
