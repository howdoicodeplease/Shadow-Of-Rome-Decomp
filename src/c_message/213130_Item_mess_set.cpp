class classMESSAGE {
public:
    void queue_update(short, unsigned char);
};
extern classMESSAGE DAT_004f0830;
int Item_mess_queue(unsigned char item_id, int num, unsigned int type);

int Item_mess_set(unsigned char item_id, int num, unsigned int type)
{
    DAT_004f0830.queue_update(-1, 255);
    return Item_mess_queue(item_id, num, type);
}
