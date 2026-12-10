struct MOTION_BASE {
    unsigned char pad[152];
    unsigned int attribute;
    unsigned char pad2[12];
    unsigned int result;
};
unsigned int probe(MOTION_BASE *self, unsigned int p0)
{
    self->attribute = (self->attribute | 8);
    if ((self->attribute & 16) != 0)
        return (self->result & 3);
    else
        return self->result;
}
