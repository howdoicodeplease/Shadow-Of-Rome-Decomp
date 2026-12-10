short Dir_move_slowdown(short* pDir, short tgt_dir, short div, short add_dir_max)
{
    short sub_dir = (tgt_dir - *pDir) & 0xfff;
    if (sub_dir >= 0x800) {
        sub_dir -= 0x1000;
    }
    short add_dir = sub_dir / div;
    if (add_dir > 0) {
        if (add_dir > add_dir_max) {
            add_dir = add_dir_max;
        }
    }
    else if (add_dir < -add_dir_max) {
        add_dir = -add_dir_max;
    }
    *pDir += add_dir;
    return add_dir;
}
