// Recovered from c_shadow.cpp: make_light_view_mat at 0x3c6af0, 1688 bytes.
// group3 clean C

#ifndef RECOVERED_MAKE_LIGHT_VIEW_MAT_CPP
#define RECOVERED_MAKE_LIGHT_VIEW_MAT_CPP

// make_light_view_mat at 0x3c6af0, 1688 bytes (c_shadow.cpp).
// Builds the seven shadow-map matrices for a light looking at center_pos:
// world->clip, world->screen, the two depth (range) matrices, the texture
// coordinate matrix and the view clip-plane matrix. The projection is sized
// so the bounding sphere of radius sphere_radius fills image_size pixels.

#include "include/vu0.h"

extern "C" void sceVu0ViewScreenMatrix(float (*m)[4], float scrz, float ax, float ay, float cx, float cy,
                                       float zmin, float zmax, float nearz, float farz);
extern "C" void sceVu0CameraMatrix(float (*m)[4], float *p, float *zd, float *yd);
extern "C" float sqrtf(float);
float Vu0_distance(float *v0, float *v1);

struct SHADOWMAP_VU_MATRIX {
    sceVu0FMATRIX m[7];
};

struct GLOBAL_MATRIX;

extern sceVu0FVECTOR DAT_00484ce0;      // static world_top_vec {0, 1, 0, 0}



void make_light_view_mat(SHADOWMAP_VU_MATRIX *pOut, float *light_pos, float *center_pos, float sphere_radius,
                         unsigned int image_size, unsigned char type)
{
    GLOBAL_MATRIX *pGm;
    sceVu0FMATRIX light_cam_mat;
    sceVu0FVECTOR light_dir;
    sceVu0FMATRIX light_dir_mat;
    sceVu0FMATRIX light_trans_mat;
    sceVu0FMATRIX light_z_mat;
    sceVu0FMATRIX light_tex_mat;
    float depth;
    float proj_sin;
    float proj_cos;
    float tangent_length;
    float proj_distance;
    float prj_ratio;
    float prj_z;

    sceVu0SubVector(light_dir, center_pos, light_pos);
    sceVu0Normalize(light_dir, light_dir);
    sceVu0UnitMatrix(light_dir_mat);
    sceVu0UnitMatrix(light_trans_mat);
    sceVu0CopyVector(light_trans_mat[3], center_pos);
    sceVu0ScaleVector(light_dir_mat[2], light_dir, 1.0f);
    sceVu0OuterProduct(light_dir_mat[0], light_dir_mat[2], DAT_00484ce0);
    sceVu0Normalize(light_dir_mat[0], light_dir_mat[0]);
    sceVu0OuterProduct(light_dir_mat[1], light_dir_mat[2], light_dir_mat[0]);
    depth = Vu0_distance(center_pos, light_pos);
    sceVu0MulMatrix(light_tex_mat, light_trans_mat, light_dir_mat);
    proj_sin = sphere_radius / depth;
    proj_cos = sqrtf(1.0f - proj_sin);
    tangent_length = depth * proj_cos;
    proj_distance = tangent_length * proj_cos;
    prj_ratio = proj_distance / (2.0f * sphere_radius * proj_cos);
    prj_z = (float)image_size * prj_ratio;
    sceVu0InversMatrix(light_cam_mat, light_tex_mat);
    if (type == 3) {
        light_z_mat[0][0] = 0.0f; light_z_mat[0][1] = 0.0f; light_z_mat[0][2] = 0.0f; light_z_mat[0][3] = 0.0f;
        light_z_mat[1][0] = 0.0f; light_z_mat[1][1] = 0.0f; light_z_mat[1][2] = 0.0f; light_z_mat[1][3] = 0.0f;
        light_z_mat[2][0] = 0.0f; light_z_mat[2][1] = 0.0f; light_z_mat[2][2] = 0.0f; light_z_mat[2][3] = 0.0f;
        light_z_mat[3][0] = 128.0f; light_z_mat[3][1] = 128.0f; light_z_mat[3][2] = 128.0f; light_z_mat[3][3] = 128.0f;
        sceVu0MulMatrix(pOut->m[2], light_z_mat, light_cam_mat);
        light_z_mat[0][0] = 0.0f; light_z_mat[0][1] = 0.0f; light_z_mat[0][2] = 0.0f; light_z_mat[0][3] = 0.0f;
        light_z_mat[1][0] = 0.0f; light_z_mat[1][1] = 0.0f; light_z_mat[1][2] = 0.0f; light_z_mat[1][3] = 0.0f;
        light_z_mat[2][0] = 0.0f; light_z_mat[2][1] = 0.0f; light_z_mat[2][2] = 0.0f; light_z_mat[2][3] = 0.0f;
        light_z_mat[3][0] = 1.0f; light_z_mat[3][1] = 0.0f; light_z_mat[3][2] = 0.0f; light_z_mat[3][3] = 0.0f;
        sceVu0CopyMatrix(pOut->m[3], light_z_mat);
    } else {
        {
            float range_scale = 127.5f / sphere_radius;
            light_z_mat[0][0] = 0.0f; light_z_mat[0][1] = 0.0f; light_z_mat[0][2] = 0.0f; light_z_mat[0][3] = 0.0f;
            light_z_mat[1][0] = 0.0f; light_z_mat[1][1] = 0.0f; light_z_mat[1][2] = 0.0f; light_z_mat[1][3] = 0.0f;
            light_z_mat[2][0] = 0.0f; light_z_mat[2][1] = range_scale; light_z_mat[2][2] = 0.0f; light_z_mat[2][3] = 0.0f;
            light_z_mat[3][0] = 128.0f; light_z_mat[3][1] = 128.0f; light_z_mat[3][2] = 128.0f; light_z_mat[3][3] = 128.0f;
            sceVu0MulMatrix(pOut->m[2], light_z_mat, light_cam_mat);
        }
        {
            float range_scale = 1.0f / sphere_radius;
            light_z_mat[0][0] = 0.0f; light_z_mat[0][1] = 0.0f; light_z_mat[0][2] = 0.0f; light_z_mat[0][3] = 0.0f;
            light_z_mat[1][0] = 0.0f; light_z_mat[1][1] = 0.0f; light_z_mat[1][2] = 0.0f; light_z_mat[1][3] = 0.0f;
            light_z_mat[2][0] = 0.5f * range_scale; light_z_mat[2][1] = 0.0f; light_z_mat[2][2] = 0.0f; light_z_mat[2][3] = 0.0f;
            light_z_mat[3][0] = 0.5f; light_z_mat[3][1] = 0.0f; light_z_mat[3][2] = 1.0f; light_z_mat[3][3] = 0.0f;
            sceVu0MulMatrix(pOut->m[3], light_z_mat, light_cam_mat);
        }
        sceVu0CopyMatrix(pOut->m[4], pOut->m[3]);
    }
    {
        sceVu0FMATRIX view_screen_mat;
        sceVu0ViewScreenMatrix(view_screen_mat, prj_z, 1.0f, 1.0f, 2048.0f, 2048.0f, 1.0f, 65535.0f, 2.0f, 655350.0f);
        sceVu0CameraMatrix(light_cam_mat, light_pos, light_dir, DAT_00484ce0);
        sceVu0MulMatrix(pOut->m[1], view_screen_mat, light_cam_mat);
    }
    {
        sceVu0FMATRIX tex_coord_mat;
        float tex_trans = -0.999f * (2048.0f / (float)image_size - 0.5f);
        float tex_scale = 0.999f / (float)image_size;
        tex_coord_mat[0][0] = tex_scale; tex_coord_mat[0][1] = 0.0f; tex_coord_mat[0][2] = 0.0f; tex_coord_mat[0][3] = 0.0f;
        tex_coord_mat[1][0] = 0.0f; tex_coord_mat[1][1] = tex_scale; tex_coord_mat[1][2] = 0.0f; tex_coord_mat[1][3] = 0.0f;
        tex_coord_mat[2][0] = 0.0f; tex_coord_mat[2][1] = 0.0f; tex_coord_mat[2][2] = 0.0f; tex_coord_mat[2][3] = 0.0f;
        tex_coord_mat[3][0] = tex_trans; tex_coord_mat[3][1] = tex_trans; tex_coord_mat[3][2] = 1.0f; tex_coord_mat[3][3] = 0.0f;
        sceVu0MulMatrix(pOut->m[5], tex_coord_mat, pOut->m[1]);
    }
    {
        float nearz = 2.0f;
        float farz = 655350.0f;
        float gsy = 2000.0f;
        float gsx = 2000.0f;
        float scrz = prj_z;
        float clipw = nearz * gsx / scrz;
        float cliph = nearz * gsy / scrz;
        float zmin = nearz;
        float zmax = farz;
        sceVu0FMATRIX world_clip_mat;
        sceVu0UnitMatrix(world_clip_mat);
        world_clip_mat[0][0] = 2.0f * nearz / (clipw + clipw);
        world_clip_mat[1][1] = 2.0f * nearz / (cliph + cliph);
        world_clip_mat[2][2] = (zmax + zmin) / (zmax - zmin);
        world_clip_mat[3][2] = -2.0f * (zmax * zmin) / (zmax - zmin);
        world_clip_mat[2][3] = 1.0f;
        world_clip_mat[3][3] = 0.0f;
        sceVu0MulMatrix(pOut->m[0], world_clip_mat, light_cam_mat);
    }
    {
        sceVu0FVECTOR cam_l;
        sceVu0FVECTOR cam_r;
        sceVu0FVECTOR cam_u;
        sceVu0FVECTOR cam_d;
        sceVu0FMATRIX view_clip_mat;
        sceVu0UnitMatrix(view_clip_mat);
        cam_d[0] = prj_z; cam_d[1] = 0.0f; cam_d[2] = -128.0f; cam_d[3] = 1.0f;
        sceVu0Normalize(cam_l, cam_d);
        cam_d[0] = -prj_z;
        sceVu0Normalize(cam_r, cam_d);
        cam_d[0] = 0.0f; cam_d[1] = prj_z; cam_d[2] = -128.0f;
        sceVu0Normalize(cam_u, cam_d);
        cam_d[1] = -prj_z;
        sceVu0Normalize(cam_d, cam_d);
        view_clip_mat[0][0] = cam_l[0];
        view_clip_mat[2][0] = cam_l[2];
        view_clip_mat[0][1] = cam_r[0];
        view_clip_mat[1][1] = 0.0f;
        view_clip_mat[2][1] = cam_r[2];
        view_clip_mat[1][2] = cam_u[1];
        view_clip_mat[2][2] = cam_u[2];
        view_clip_mat[1][3] = cam_d[1];
        view_clip_mat[2][3] = cam_d[2];
        view_clip_mat[3][3] = 0.0f;
        sceVu0MulMatrix(pOut->m[6], view_clip_mat, light_cam_mat);
    }
}

#endif
