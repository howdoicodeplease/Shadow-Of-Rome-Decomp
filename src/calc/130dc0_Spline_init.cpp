// Recovered from calc.cpp: Spline_init at 0x130dc0, 320 bytes.
// big10 clean C

// Recovered from Spline_init at 0x130dc0, 320 bytes.
// Fixed-point natural cubic spline set-up: d[] holds the knot spacing
// (x[i+1] - x[i], 8.8) and z[] receives the second derivatives after a
// forward elimination and back substitution.

#ifndef RECOVERED_SPLINE_INIT_CPP
#define RECOVERED_SPLINE_INIT_CPP

void Spline_init(int *z, int *x, unsigned int div_num)
{
    int d[66];
    int i;
    int t;
    unsigned int div_num1;

    div_num1 = div_num + 1;
    i = 0;
    do {
        d[i + 1] = ((x[i + 1] - x[i]) << 8) | 1;
    } while (++i < div_num1);
    z[0] = 0;
    z[1] = d[2] - d[1];
    z[div_num1] = 0;
    d[1] = 1024;
    i = 1;
    do {
        t = 0x10000 / d[i];
        z[i + 1] = d[i + 2] - d[i + 1] - ((t * z[i]) >> 8);
        d[i + 1] = 1024 - t;
    } while (++i < div_num);
    z[div_num] -= z[div_num1];
    for (i = div_num1 - 1; i > 0; i--) {
        z[i] = (((z[i] - z[i + 1]) << 4) / d[i]) << 4;
    }
}

#endif
