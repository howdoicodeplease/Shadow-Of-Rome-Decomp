struct DMG_TAIL {
    char pad[0x726];
    short cur;
    short limit;
    short max;
};

class classEMNPC_CORE {
public:
    void total_damage_add(int dmg);
};

void classEMNPC_CORE::total_damage_add(int dmg)
{
    unsigned int* self = (unsigned int*)this;
    DMG_TAIL* hdr = (DMG_TAIL*)self;

    hdr->cur += (short)dmg;
    if (hdr->limit < 1) {
        hdr->limit = hdr->max;
    }
    return;
}
