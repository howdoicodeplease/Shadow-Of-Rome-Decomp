class classCHARACTER;
class classENEMY_MAN {
public:
    int scene_talk_disable_check(classCHARACTER* pChar);
};

int classENEMY_MAN::scene_talk_disable_check(classCHARACTER* pChar)
{
    unsigned int* self = (unsigned int*)this;
    if (pChar == 0) return 0;
    int mask = *(volatile signed char *)(((char*)self + 0xc));
    int shift = *(unsigned char *)(((char*)pChar + 0x450));
    return (unsigned char)(((mask & (1 << shift)) != 0) ^ 1);
}
