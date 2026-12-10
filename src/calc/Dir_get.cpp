extern "C" float FUN_0011f840(float, float);

short Dir_get(float x1, float y1, float x2, float y2)
{
    float dx = x2 - x1;
    float dy = y2 - y1;
    return (short)((short)(int)(FUN_0011f840(dx, dy) * 651.8986206054688f) & 0xfff);
}
