// Recovered from c_motion_base.cpp: Motion_need_work_size at 0x23c6c0, 208 bytes.
// inline_miner clean C

#ifndef RECOVERED_MOTION_NEED_WORK_SIZE_CPP
#define RECOVERED_MOTION_NEED_WORK_SIZE_CPP

// Motion_need_work_size (0x23c6c0)

unsigned int Motion_need_work_size(unsigned char mot_type, unsigned char mot_work_num, unsigned char ik_num, unsigned char add_flag)
{
    unsigned int size;

    size = 0;
    switch (mot_type) {
    case 1:
        size += 0x214;
        size += mot_work_num * 0x330;
        size += 0x40;
        size += mot_work_num * 0x100 * ik_num;
        size += 0x10;
        size += ik_num * 0x70;
        break;
    case 2:
        size += 0xd4;
        break;
    case 3:
        size += 0x1e4;
        break;
    }
    if (add_flag & 1) {
        size += 0x1e4;
    }
    if (add_flag & 2) {
        size += 0x88;
    }
    if (add_flag & 4) {
        size += 0x2c;
    }
    return size;
}

#endif
