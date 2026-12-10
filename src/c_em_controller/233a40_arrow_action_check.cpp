class classEM_CONTROLLER {
public:
    unsigned char pad[0x814];
    unsigned char* mpList;
    int arrow_action_check(unsigned int id);
};

int classEM_CONTROLLER::arrow_action_check(unsigned int id)
{
    unsigned char* p = mpList;
    if (p == 0) {
        return 0;
    }
    while (*p != 0xff) {
        if (*p == id) {
            return 1;
        }
        p++;
    }
    return 0;
}
