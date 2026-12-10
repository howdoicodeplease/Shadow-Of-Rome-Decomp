int Dir_value_get(int ang)
{
    int v = ang & 0xfff;
    if (v > 0x800) {
        v -= 0x1000;
    }
    return v;
}
