// Em02_down_ud_check  0x256790  (148 bytes)  from em02.cpp
// Em02_down_ud_check.  Reads the model's motion number and accepts eight
// specific motion ids (211, 118, 137, 117, 136, 133, 142, 128), returning 1
// for any of them and 0 otherwise.
//
// A stacked-label switch with the cases listed in *reverse* retail order is
// what reproduces the linear `beq` chain: MWCC dispatches in reverse source
// order, so listing 128, 142, 133, 136, 117, 137, 118, 211 yields retail's
// 211, 118, 137, 117, 136, 133, 142, 128 probes with one shared return-1
// block.  A `||` chain instead collapses 117/118 and 136/137 into range tests.

class classCHARACTER {
};

extern "C" unsigned char motion_no_get__18classMOTION_SPLINEFUi(void *,
                                                                unsigned int);

int Em02_down_ud_check(classCHARACTER *p)
{
    unsigned char v =
        motion_no_get__18classMOTION_SPLINEFUi(
            *(void **)((char *)p + 0x21c), 0);
    switch (v) {
    case 128:
    case 142:
    case 133:
    case 136:
    case 117:
    case 137:
    case 118:
    case 211:
        return 1;
    }
    return 0;
}
