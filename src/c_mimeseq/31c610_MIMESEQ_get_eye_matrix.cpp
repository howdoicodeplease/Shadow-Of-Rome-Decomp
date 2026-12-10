// Recovered from c_mimeseq.cpp: MIMESEQ_get_eye_matrix at 0x31c610, 264 bytes.
// small thread: MIMESEQ_get_eye_matrix

#ifndef RECOVERED_MIMESEQ_GET_EYE_MATRIX_CPP
#define RECOVERED_MIMESEQ_GET_EYE_MATRIX_CPP

// MIMESEQ_get_eye_matrix  0x31c610  (264 bytes)  from c_mimeseq.cpp
// Builds a look-at rotation from a view direction: normalises it, takes
// the side axis from the up vector, then the true up axis, and writes
// the three axes as the matrix columns.

extern float line_vec[4];
extern float DAT_00556bd0[4];
extern float y_vec[4];
extern float DAT_0046b220[4];

extern "C" void sceVu0Normalize(float *v0, float *v1);
extern "C" void sceVu0OuterProduct(float *v0, float *v1, float *v2);

void MIMESEQ_get_eye_matrix(float *vec, float (*m)[4])
{
    sceVu0Normalize(line_vec, vec);
    sceVu0OuterProduct(DAT_00556bd0, DAT_0046b220, line_vec);
    sceVu0Normalize(DAT_00556bd0, DAT_00556bd0);
    sceVu0OuterProduct(y_vec, line_vec, DAT_00556bd0);
    m[0][0] = DAT_00556bd0[0];
    m[0][1] = y_vec[0];
    m[0][2] = line_vec[0];
    m[0][3] = 0.0f;
    m[1][0] = DAT_00556bd0[1];
    m[1][1] = y_vec[1];
    m[1][2] = line_vec[1];
    m[1][3] = 0.0f;
    m[2][0] = DAT_00556bd0[2];
    m[2][1] = y_vec[2];
    m[2][2] = line_vec[2];
    m[2][3] = 0.0f;
    m[3][0] = 0.0f;
    m[3][1] = 0.0f;
    m[3][2] = 0.0f;
    m[3][3] = 1.0f;
}

#endif
