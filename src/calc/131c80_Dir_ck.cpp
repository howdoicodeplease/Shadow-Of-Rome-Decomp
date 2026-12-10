short Dir_ck(short now_dir, short tgt_dir, short range_dir)
{
    int dir = tgt_dir - now_dir + range_dir;
    dir &= 0xfff;
    if (dir < range_dir + range_dir) {
        return 0;
    }
    dir = (dir - range_dir) & 0xfff;
    if (dir >= 2048) {
        return range_dir;
    }
    return -range_dir;
}
