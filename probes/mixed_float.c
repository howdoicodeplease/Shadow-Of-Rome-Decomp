/* Standalone probe for mixed integer and floating-point arguments. */
float probe_mixed_float(float input, int offset, float scale, float bias)
{
    return (input + (float)offset) * scale + bias;
}
