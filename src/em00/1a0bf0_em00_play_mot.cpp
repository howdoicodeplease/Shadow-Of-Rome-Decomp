// em00_play_mot  0x1a0bf0  (104 bytes)  from em00.cpp
// em00_play_mot.  Switches on the motion id: case 29 checks the pointer at
// +0x51c and, when its byte at +2 is 42, stores 49 at +0x4c9; case 167 is
// empty.  The flag must be assigned through an explicit if/else (`v = 1; else
// v = 0;`) and the cases listed 167 then 29 so the reverse dispatcher emits
// retail's 29-then-167 probes and the speculative `b true; li v,1` block.

class classEMNPC_EX {
};

void em00_play_mot(classEMNPC_EX *p, int id)
{
    switch (id) {
    case 167:
        break;
    case 29:
        {
            int v;
            if (*(void **)((char *)p + 0x51c) != 0 &&
                *(unsigned char *)(*(char **)((char *)p + 0x51c) + 2) ==
                    42) {
                v = 1;
            } else {
                v = 0;
            }
            if (v != 0) {
                *(unsigned char *)((char *)p + 0x4c9) = 49;
            }
        }
        break;
    }
}
