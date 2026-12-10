// Em00_down_ud_check  0x1990f0  (196 bytes)  from em00.cpp
// Em00_down_ud_check.  Reads the model's motion number and accepts thirteen
// specific motion ids, returning 1 for any of them and 0 otherwise.
//
// Same recipe as Em02_down_ud_check: a stacked-label switch with the cases
// listed in reverse retail order (128, 142, 131, 135, 117, 115, 119, 121, 120,
// 137, 118, 211, 224) produces retail's 224, 211, 118, 137, 120, 121, 119, 115,
// 117, 135, 131, 142, 128 probes with one shared return-1 block.  Free function
// taking classCHARACTER *; the model call is motion_no_get(m21c, 0).

class classCHARACTER {
};

extern "C" unsigned char motion_no_get__18classMOTION_SPLINEFUi(void *,
                                                                unsigned int);

int Em00_down_ud_check(classCHARACTER *p)
{
    unsigned char v =
        motion_no_get__18classMOTION_SPLINEFUi(
            *(void **)((char *)p + 0x21c), 0);
    switch (v) {
    case 128:
    case 142:
    case 131:
    case 135:
    case 117:
    case 115:
    case 119:
    case 121:
    case 120:
    case 137:
    case 118:
    case 211:
    case 224:
        return 1;
    }
    return 0;
}
