// Recovered from c_shop.cpp: total_goods_num_get at 0x3099f0, 3396 bytes.
// big10 clean C

#ifndef RECOVERED_TOTAL_GOODS_NUM_GET_CPP
#define RECOVERED_TOTAL_GOODS_NUM_GET_CPP

class classSCENARIO {
public:
    unsigned char item_check(unsigned char lv, unsigned int no);
};

class classSHOP {
public:
    static unsigned char total_goods_num_get(void);
};

extern classSCENARIO DAT_00551c00;
extern unsigned short DAT_004be338;

static inline bool pl_kind_is_main(void)
{
    return ((DAT_004be338 >> 4) & 0xf) == 0 || ((DAT_004be338 >> 4) & 0xf) == 3;
}

static inline unsigned char pl_item_lv(void)
{
    return pl_kind_is_main() ? (unsigned char)0
                             : (((DAT_004be338 >> 4) & 0xf) == 1 ? (unsigned char)1
                                                                 : (unsigned char)2);
}

unsigned char classSHOP::total_goods_num_get(void)
{
    unsigned char cnt;

    cnt = 0;
    if (DAT_00551c00.item_check(pl_item_lv(), 146)) cnt++;
    if (DAT_00551c00.item_check(pl_item_lv(), 147)) cnt++;
    if (DAT_00551c00.item_check(pl_item_lv(), 148)) cnt++;
    if (DAT_00551c00.item_check(pl_item_lv(), 149)) cnt++;
    if (DAT_00551c00.item_check(pl_item_lv(), 150)) cnt++;
    if (DAT_00551c00.item_check(pl_item_lv(), 151)) cnt++;
    if (DAT_00551c00.item_check(pl_item_lv(), 152)) cnt++;
    if (DAT_00551c00.item_check(pl_item_lv(), 153)) cnt++;
    if (DAT_00551c00.item_check(pl_item_lv(), 154)) cnt++;
    if (DAT_00551c00.item_check(pl_item_lv(), 155)) cnt++;
    if (DAT_00551c00.item_check(pl_item_lv(), 156)) cnt++;
    if (DAT_00551c00.item_check(pl_item_lv(), 157)) cnt++;
    if (DAT_00551c00.item_check(pl_item_lv(), 158)) cnt++;
    if (DAT_00551c00.item_check(pl_item_lv(), 159)) cnt++;
    if (DAT_00551c00.item_check(pl_item_lv(), 160)) cnt++;
    if (DAT_00551c00.item_check(pl_item_lv(), 161)) cnt++;
    if (DAT_00551c00.item_check(pl_item_lv(), 162)) cnt++;
    if (DAT_00551c00.item_check(pl_item_lv(), 163)) cnt++;
    if (DAT_00551c00.item_check(pl_item_lv(), 164)) cnt++;
    if (DAT_00551c00.item_check(pl_item_lv(), 165)) cnt++;
    if (DAT_00551c00.item_check(pl_item_lv(), 166)) cnt++;
    if (DAT_00551c00.item_check(pl_item_lv(), 167)) cnt++;
    if (DAT_00551c00.item_check(pl_item_lv(), 168)) cnt++;
    if (DAT_00551c00.item_check(pl_item_lv(), 169)) cnt++;
    if (DAT_00551c00.item_check(pl_item_lv(), 170)) cnt++;
    if (DAT_00551c00.item_check(pl_item_lv(), 171)) cnt++;
    if (DAT_00551c00.item_check(pl_item_lv(), 172)) cnt++;
    if (DAT_00551c00.item_check(pl_item_lv(), 173)) cnt++;
    if (DAT_00551c00.item_check(pl_item_lv(), 174)) cnt++;
    if (DAT_00551c00.item_check(pl_item_lv(), 175)) cnt++;
    return cnt;
}

#endif
