short Dir_move_rate(short dir, short tgt_dir, float rate)
{
    short uVar1 = (short)((tgt_dir - dir) & 0xfff);
    if (0x800 < uVar1) {
        uVar1 = uVar1 - 0x1000;
    }
    return dir + (short)((int)((float)uVar1 * rate));
}
