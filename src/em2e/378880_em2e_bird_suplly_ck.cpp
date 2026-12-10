// em2e_bird_suplly_ck  0x378880  (288 B)  from em2e.cpp
// Bird supply timer.  If em2e_bird_num_ck(pEm, 0) is zero, the pFree+0x1e
// timer is decremented; at zero it runs up to three em2e_set_bird(pEm, 0)
// attempts (only while pFree+0x38 is positive), decrementing pFree+0x38 on
// success and finally setting pFree+0x1e to 900/120 for success/failure.
// Otherwise pFree+0x1e is set to 900.  The second stage mirrors it for
// type 2: pFree+0x20 counts down, then em2e_set_bird(pEm, 2) reloads it to 900.
//
// The first branch must be written inverted:
//
//   if (em2e_bird_num_ck(pEm, 0) == 0) { large chain }
//   else { *(short *)(pFree + 0x1e) = 900; }
//
// The positive form puts the small 900 block inline and branches to the large
// chain, 60 words off.  The success flag test must be `if (result)`, not
// `if (result != 0)`: the latter masks the unsigned char with andi and shifts
// the cold block by two words (39 words off).  The callees are declared int so
// their return tests use bnez/beqz directly.  Verified byte-exact.

class classEMNPC_EX {
public:
    char pad9a0[0x9a0];
    char m9a0[0x40];
};

int em2e_bird_num_ck(classEMNPC_EX *, unsigned char);
int em2e_set_bird(classEMNPC_EX *, unsigned char);

unsigned char em2e_bird_suplly_ck(classEMNPC_EX *pEm)
{
    char *pFree = (char *)pEm + 0x9a0;
    unsigned char result;
    int i;
    if (em2e_bird_num_ck(pEm, 0) == 0) {
        if (*(short *)(pFree + 0x1e) != 0) {
            (*(short *)(pFree + 0x1e))--;
        }
        else {
            result = 0;
            for (i = 0; i < 3; i++) {
                if (*(unsigned char *)(pFree + 0x38) > 0) {
                    if (em2e_set_bird(pEm, 0) != 0) {
                        result = 1;
                        (*(unsigned char *)(pFree + 0x38))--;
                    }
                }
            }
            if (result)
                *(short *)(pFree + 0x1e) = 900;
            else
                *(short *)(pFree + 0x1e) = 120;
        }
    }
    else {
        *(short *)(pFree + 0x1e) = 900;
    }
    if (em2e_bird_num_ck(pEm, 2) == 0) {
        if (*(short *)(pFree + 0x20) != 0) {
            (*(short *)(pFree + 0x20))--;
        }
        else {
            em2e_set_bird(pEm, 2);
            *(short *)(pFree + 0x20) = 900;
        }
    }
    return 0;
}
