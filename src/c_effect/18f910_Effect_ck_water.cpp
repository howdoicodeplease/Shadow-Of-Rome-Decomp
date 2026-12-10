// Effect_ck_water  0x18f910  (88 bytes)  from c_effect.cpp
// Tests whether the point at `pos` is at or below the water surface.  The
// water height is obtained through Effect_get_water_height(pos, &height); a
// result other than 1 fails immediately, otherwise the point passes when
// pos[1] <= height.
//
// The nested `if (call == 1) { if (pos[1] <= height) return 1; } return 0;`
// shape shares retail's trailing `move v0,zero` block.  A result-local form
// with `int ret = 0` inverts the first test and is fourteen words off.

extern "C" int Effect_get_water_height(float *, float *);

int Effect_ck_water(float *pos)
{
    float height;
    if (Effect_get_water_height(pos, &height) == 1) {
        if (pos[1] <= height)
            return 1;
    }
    return 0;
}
