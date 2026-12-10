class classCOLOSSEUM {
public:
    int end_demo_check();
};

int classCOLOSSEUM::end_demo_check()
{
    if ((*(unsigned int*)0x4ea16c & 4) != 0) {
        unsigned char v = *(unsigned char *)(((char*)this + 0x24));
        if ((v & 0x80) != 0) {
            return v & 0x7f;
        }
    }
    return 0;
}
