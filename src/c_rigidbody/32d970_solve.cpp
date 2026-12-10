// Recovered from c_rigidbody.cpp: solve at 0x32d970, 512 bytes.
// LU back-substitution 3x3; for (i = 3; --i >= 0;)

#ifndef RECOVERED_SOLVE_CPP
#define RECOVERED_SOLVE_CPP

void solve(float (*a)[3], float * b, int * ip, float * x)
{
    int i;
    int j;
    int ii;
    float t;

    for (i = 0; i < 3; i++) {
        ii = ip[i];
        t = b[ii];
        for (j = 0; j < i; j++) {
            t -= x[j] * a[ii][j];
        }
        x[i] = t;
    }
    for (i = 3; --i >= 0;) {
        t = x[i];
        ii = ip[i];
        for (j = i + 1; j < 3; j++) {
            t -= x[j] * a[ii][j];
        }
        x[i] = t / a[ii][i];
    }
}

#endif
