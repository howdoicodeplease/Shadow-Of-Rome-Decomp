/* Standalone probe for a virtual call through an abstract interface. */
class ProbeTransform {
public:
    virtual unsigned int apply(unsigned int value) = 0;
};

unsigned int probe_dispatch(ProbeTransform &transform, unsigned int value)
{
    return transform.apply(value) ^ 0x55u;
}
