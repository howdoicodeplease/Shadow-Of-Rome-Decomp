// main  0x3edb70  (116 B)  from salvo_list.cpp
// State 0 calls pad_check, state 1 returns -1, then increments the byte at
// +3 and returns the state result.  Verified byte-exact.

class classSALVO_LIST {
public:
    char pad0[4];
    void pad_check();
    int main();
};

int classSALVO_LIST::main()
{
    int ret = 0;
    switch (((unsigned char *)this)[0]) {
    case 0:
        pad_check();
        break;
    case 1:
        ret = -1;
        break;
    }
    ++((unsigned char *)this)[3];
    return ret;
}
