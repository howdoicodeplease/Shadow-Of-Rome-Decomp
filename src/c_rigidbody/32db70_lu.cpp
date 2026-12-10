// Recovered from c_rigidbody.cpp: lu at 0x32db70, 568 bytes.
// tooling clean C

#ifndef RECOVERED_LU_CPP
#define RECOVERED_LU_CPP

// lu at 0x32db70: LU decomposition of a 3x3 matrix with partial pivoting
// (scaled by each row's largest element). Rows are permuted through ip;
// returns the determinant, 0 for a singular matrix.

#define N 3
#define FABS(x) (((x) < 0.0f) ? -(x) : (x))

float lu(float a[][N], int *ip)
{
    int i, j, k, ii, ik;
    float t, u, det;
    float weight[N];

    det = 0.0f;
    for (k = 0; k < N; k++) {
        ip[k] = k;
        u = 0.0f;
        for (j = 0; j < N; j++) {
            t = FABS(a[k][j]);
            u = (t > u) ? t : u;
        }
        if (u == 0.0f) goto EXIT;
        weight[k] = 1.0f / u;
    }
    det = 1.0f;
    for (k = 0; k < N; k++) {
        u = -1.0f;
        for (i = k; i < N; i++) {
            ii = ip[i];
            t = FABS(a[ii][k]) * weight[ii];
            if (t > u) {
                u = t;
                j = i;
            }
        }
        ik = ip[j];
        if (j != k) {
            ip[j] = ip[k];
            ip[k] = ik;
            det = -det;
        }
        u = a[ik][k];
        det *= u;
        if (u == 0.0f) goto EXIT;
        for (i = k + 1; i < N; i++) {
            ii = ip[i];
            t = (a[ii][k] /= u);
            for (j = k + 1; j < N; j++)
                a[ii][j] -= t * a[ik][j];
        }
    }
EXIT:
    return det;
}

#endif
