// Recovered from c_rigidbody.cpp: calc_mass_matrix at 0x32ddb0, 260 bytes.
// inverse effective-mass matrix (1/m)I - [r]x Ig^-1 [r]x

#ifndef RECOVERED_CALC_MASS_MATRIX_CPP
#define RECOVERED_CALC_MASS_MATRIX_CPP

// Recovered from c_rigidbody.cpp: calc_mass_matrix at 0x32ddb0, 260 bytes.
// Builds the inverse effective-mass matrix of a rigid body for an impulse
// applied at pos (relative to the centre of mass), with Ig the principal
// moments of inertia:
//   out = (1/mass) I - [pos]x Ig^-1 [pos]x
// Row and column 3 are zero.

void calc_mass_matrix(float (*out)[4], float mass, float * Ig, float * pos)
{
    float a;
    float b;
    float c;
    float inv_mass;

    inv_mass = 1.0f / mass;
    a = 1.0f / Ig[0];
    b = 1.0f / Ig[1];
    c = 1.0f / Ig[2];

    out[0][0] = inv_mass + (pos[2] * (b * pos[2]) + pos[1] * (c * pos[1]));
    out[0][1] = pos[1] * (-c * pos[0]);
    out[0][2] = pos[2] * (-b * pos[0]);
    out[0][3] = 0.0f;
    out[1][0] = out[0][1];
    out[1][1] = inv_mass + (pos[0] * (c * pos[0]) + pos[2] * (a * pos[2]));
    out[1][2] = pos[2] * (-a * pos[1]);
    out[1][3] = 0.0f;
    out[2][0] = out[0][2];
    out[2][1] = out[1][2];
    out[2][2] = inv_mass + (pos[1] * (a * pos[1]) + pos[0] * (b * pos[0]));
    out[2][3] = 0.0f;
    out[3][0] = 0.0f;
    out[3][1] = 0.0f;
    out[3][2] = 0.0f;
    out[3][3] = 0.0f;
}

#endif
