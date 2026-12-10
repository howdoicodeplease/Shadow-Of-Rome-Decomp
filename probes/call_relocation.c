/* Independent probe for a linker-resolved call target. */
extern unsigned int probe_callee(unsigned int input);

unsigned int probe_call_external(unsigned int input)
{
    return probe_callee(input) + 5u;
}
