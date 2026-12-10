class classEM_CONTROLLER;
class classOM {
public:
    unsigned char pad0[2];
    unsigned char m2;
    unsigned char pad1[0x1a - 3];
    unsigned char m1a;
};
class classEM_CONTROLLER {
public:
    unsigned char pad[0x6e4];
    classOM* mpOm;
};

int coded_func15(classEM_CONTROLLER* self, int a1, int a2, int a3, int a4)
{
    classOM* om = self->mpOm;
    if (om != 0) {
        if (om->m2 == 0x56 && om->m1a == 0) {
            return 1;
        }
    }
    return 0;
}
