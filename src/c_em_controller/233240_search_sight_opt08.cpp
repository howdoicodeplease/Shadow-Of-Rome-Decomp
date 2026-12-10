class classCHARACTER {
public:
    unsigned char pad[1];
    unsigned char m1;
    unsigned char pad2[0x772 - 2];
    signed char m772;
};

int search_sight_opt08(classCHARACTER* self, unsigned long opt)
{
    switch (self->m1) {
    case 2:
    case 1:
        return self->m772 != 0;
    }
    return 0;
}
