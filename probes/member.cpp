/* Standalone probe for CodeWarrior member-function code generation. */
class ProbeCounter {
public:
    unsigned int value;
    unsigned int step;

    unsigned int advance(unsigned int count);
};

unsigned int ProbeCounter::advance(unsigned int count)
{
    value += step * count;
    return value;
}
