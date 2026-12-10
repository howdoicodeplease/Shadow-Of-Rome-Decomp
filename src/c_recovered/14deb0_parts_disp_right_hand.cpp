struct MDL {
    char pad[0x128];
    unsigned int disp;
};

class classMODEL {
public:
    void parts_disp_right_hand(int no);
};

void classMODEL::parts_disp_right_hand(int no)
{
  MDL* m = (MDL*)this;
  m->disp &= 0xfffffff0;
  if ((no >= 0) && (no < 0x10)) {
    m->disp |= no;
  }
}
