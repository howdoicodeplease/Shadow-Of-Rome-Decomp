// com_damage_change  0x1b94d0  (168 bytes)  from com_damage.cpp
// classCHARACTER::com_damage_change.  Clears the four hit-state bytes when the
// +0x48e flag is set, stores the two damage ids at +0x664/+0x668, looks up a
// pointer in the table at 0x4376f0 indexed by the *signed* byte at +0x664, then
// applies the +0x13500/+0x13600 damage offset for ids 53/54 unless the +1
// byte is set.
//
// The +0x664/+0x668 stores are byte stores of the int arguments, the table
// index is a signed-char load, and the +0x14 accumulator is read as a byte but
// written as a dword.

class classCHARACTER {
public:
    char pad0[1];
    unsigned char m1;
    char pad1[0x14 - 0x2];
    unsigned int m14;
    char pad2[0x48c - 0x18];
    signed char m48c;
    char pad3[0x48e - 0x48d];
    signed char m48e;
    char pad4[0x4c8 - 0x48f];
    signed char m4c8;
    char pad5[0x4cd - 0x4c9];
    signed char m4cd;
    char pad6[0x664 - 0x4ce];
    signed char m664;
    char pad7[0x668 - 0x665];
    signed char m668;
    char pad8[0x678 - 0x669];
    int m678;

    void com_damage_change(int a1, int a2, int a3);
};

extern int DAT_004376f0[];

void classCHARACTER::com_damage_change(int a1, int a2, int a3)
{
    if (m48e != 0) {
        m48c = 0;
        m48e = 0;
        m4cd = 0;
        m4c8 = 0;
    }
    m664 = (signed char)a1;
    m668 = (signed char)a2;
    m678 = DAT_004376f0[m664];
    if (m1 != 0) {
        return;
    }
    switch (a3) {
    case 53:
        *(unsigned int *)((char *)this + 0x14) =
            *(unsigned char *)((char *)this + 0x14) + 0x13500;
        break;
    case 54:
        *(unsigned int *)((char *)this + 0x14) =
            *(unsigned char *)((char *)this + 0x14) + 0x13600;
        break;
    }
}
