/* bzlib.cpp: binary search of the cumulative-frequency table.
 * Retail keeps 0/256 as the bounds and returns the low bound.  Written as a
 * bottom-tested loop with the *inverted* test (>= first, nb arm first) so that
 * 3.0-011126 produces retail's bnez-to-then layout and fills the back-edge
 * delay slot with the bound sum.  With the plain `<` test the arms and the
 * bnez/beqz sense come out the other way round (two words off). */

int indexsintoF(int indx, int *cftab)
{
    int nb = 0;
    int na = 256;
    int mid;
    do {
        mid = (nb + na) >> 1;
        if (indx >= cftab[mid]) {
            nb = mid;
        }
        else {
            na = mid;
        }
    } while (na - nb != 1);
    return nb;
}
