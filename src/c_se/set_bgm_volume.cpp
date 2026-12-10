extern "C" int FUN_0027da90(int);

extern "C" int set_bgm_volume(int unused, unsigned int volume)
{
    int scaled = (int)(volume & 0xff) * 32767;
    return FUN_0027da90((unsigned short)(scaled / 100));
}
