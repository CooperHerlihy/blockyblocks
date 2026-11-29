#ifndef BB_MATH_H
#define BB_MATH_H

#include "bb.h"

typedef struct vec2 {
    f32 x, y;
} vec2;

static inline vec2 bb_vec2_add(vec2 l, vec2 r)
{
    return (vec2){l.x + r.x, l.y + r.y};
}

static inline vec2 bb_vec2_sub(vec2 l, vec2 r)
{
    return (vec2){l.x - r.x, l.y - r.y};
}

static inline vec2 bb_vec2_mul(vec2 l, f32 r)
{
    return (vec2){l.x * r, l.y * r};
}

static inline vec2 bb_vec2_div(vec2 l, f32 r)
{
    return (vec2){l.x / r, l.y / r};
}

static inline f32 bb_vec2_dot(vec2 l, vec2 r)
{
    return l.x * r.x + l.y * r.y;
}

f32 bb_vec2_length(vec2 v);
vec2 bb_vec2_normalize(vec2 v);
f32 bb_vec2_cross(vec2 l, vec2 r);

typedef struct vec3 {
    f32 x, y, z;
} vec3;

static inline vec3 bb_vec3_add(vec3 l, vec3 r)
{
    return (vec3){l.x + r.x, l.y + r.y, l.z + r.z};
}

static inline vec3 bb_vec3_sub(vec3 l, vec3 r)
{
    return (vec3){l.x - r.x, l.y - r.y, l.z - r.z};
}

static inline vec3 bb_vec3_mul(vec3 l, f32 r)
{
    return (vec3){l.x * r, l.y * r, l.z * r};
}

static inline vec3 bb_vec3_div(vec3 l, f32 r)
{
    return (vec3){l.x / r, l.y / r, l.z / r};
}

static inline f32 bb_vec3_dot(vec3 l, vec3 r)
{
    return l.x * r.x + l.y * r.y + l.z * r.z;
}

f32 bb_vec3_length(vec3 v);
vec3 bb_vec3_normalize(vec3 v);
vec3 bb_vec3_cross(vec3 l, vec3 r);

typedef struct vec4 {
    f32 x, y, z, w;
} vec4;

static inline vec4 bb_vec4_add(vec4 l, vec4 r)
{
    return (vec4){l.x + r.x, l.y + r.y, l.z + r.z, l.w + r.w};
}

static inline vec4 bb_vec4_sub(vec4 l, vec4 r)
{
    return (vec4){l.x - r.x, l.y - r.y, l.z - r.z, l.w - r.w};
}

static inline vec4 bb_vec4_mul(vec4 l, f32 r)
{
    return (vec4){l.x * r, l.y * r, l.z * r, l.w * r};
}

static inline vec4 bb_vec4_div(vec4 l, f32 r)
{
    return (vec4){l.x / r, l.y / r, l.z / r, l.w / r};
}

static inline f32 bb_vec4_dot(vec4 l, vec4 r)
{
    return l.x * r.x + l.y * r.y + l.z * r.z + l.w * r.w;
}

f32 bb_vec4_length(vec4 v);
vec4 bb_vec4_normalize(vec4 v);

/**
 * Matrices are column major for use with OpenGL
 */

typedef struct mat2 {
    vec2 x, y;
} mat2;

mat2 bb_mat2_identity(void);
mat2 bb_mat2_add(mat2 l, mat2 r);
mat2 bb_mat2_sub(mat2 l, mat2 r);
mat2 bb_mat2_mul(mat2 l, mat2 r);
vec2 bb_mat2_mul_vec(mat2 l, vec2 r);
mat2 bb_mat2_mul_scalar(mat2 l, f32 r);
mat2 bb_mat2_div_scalar(mat2 l, f32 r);

typedef struct mat3 {
    vec3 x, y, z;
} mat3;

mat3 bb_mat3_identity(void);
mat3 bb_mat3_add(mat3 l, mat3 r);
mat3 bb_mat3_sub(mat3 l, mat3 r);
mat3 bb_mat3_mul(mat3 l, mat3 r);
vec3 bb_mat3_mul_vec(mat3 l, vec3 r);
mat3 bb_mat3_mul_scalar(mat3 l, f32 r);
mat3 bb_mat3_div_scalar(mat3 l, f32 r);

typedef struct mat4 {
    vec4 x, y, z, w;
} mat4;

mat4 bb_mat4_identity(void);
mat4 bb_mat4_add(mat4 l, mat4 r);
mat4 bb_mat4_sub(mat4 l, mat4 r);
mat4 bb_mat4_mul(mat4 l, mat4 r);
vec4 bb_mat4_mul_vec(mat4 l, vec4 r);
mat4 bb_mat4_mul_scalar(mat4 l, f32 r);
mat4 bb_mat4_div_scalar(mat4 l, f32 r);

typedef struct quat {
    f32 r, i, j, k;
} quat;

static inline quat bb_quat_identity(void)
{
    return (quat){1.0f, 0.0f, 0.0f, 0.0f};
}

static inline quat bb_quat_add(quat l, quat r)
{
    return (quat){l.r + r.r, l.i + r.i, l.j + r.j, l.k + r.k};
}

static inline quat bb_quat_sub(quat l, quat r)
{
    return (quat){l.r - r.r, l.i - r.i, l.j - r.j, l.k - r.k};
}

static inline quat bb_quat_mul(quat l, quat r)
{
    return (quat){
        l.r * r.r - l.i * r.i - l.j * r.j - l.k * r.k,
        l.r * r.i + l.i * r.r + l.j * r.k - l.k * r.j,
        l.r * r.j - l.i * r.k + l.j * r.r + l.k * r.i,
        l.r * r.k + l.i * r.j - l.j * r.i + l.k * r.r,
    };
}

static inline quat bb_quat_conjugate(quat q)
{
    return (quat){q.r, -q.i, -q.j, -q.k};
}

f32 bb_quat_length(quat q);
quat bb_quat_normalize(quat q);

/**
 * Axis must be normalized, angle in radians
 */
quat bb_quat_from_axis_angle(vec3 axis, f32 angleRad);

/**
 * Rotation taking normalized vector a to normalized vector b
 */
quat bb_quat_from_difference(vec3 a, vec3 b);

vec3 bb_quat_rotate_vec3(quat q, vec3 v);
vec4 bb_quat_rotate_vec4(quat q, vec4 v);
mat3 bb_quat_rotate_mat3(quat q, mat3 m);
mat4 bb_quat_rotate_mat4(quat q, mat4 m);

mat4 bb_mat4_perspective(f32 aspect, f32 fovRad, f32 nearPlane, f32 farPlane);
mat4 bb_mat4_view(vec3 position, quat rotation);

struct bb_raycast {
    f32 t;
    vec3 norm;
};

struct bb_ray {
    vec3 pos;
    vec3 dir;
};

vec3 bb_ray_at(struct bb_ray ray, f32 t);

struct bb_plane {
    vec3 norm;
    f32 d;
};

struct bb_plane bb_plane_from_point(vec3 norm, vec3 point);

struct bb_box {
    vec3 begin;
    vec3 end;
};

bool bb_box_contains_point(struct bb_box box, vec3 point);

bool bb_raycast_plane(struct bb_ray ray, struct bb_plane plane, struct bb_raycast* cast);

bool bb_raycast_box(struct bb_ray ray, struct bb_box box, struct bb_raycast* cast);

f32 bb_lerp(f32 a, f32 b, f32 t);
f32 bb_lerp_smooth(f32 a, f32 b, f32 t);
f32 bb_lerp_smooth_quintic(f32 a, f32 b, f32 t);

u32 bb_noise(u32 seed, u32 pos);
u32 bb_noise2(u32 seed, u32 x, u32 y);
u32 bb_noise3(u32 seed, u32 x, u32 y, u32 z);
u32 bb_noise4(u32 seed, u32 x, u32 y, u32 z, u32 w);

// range 0.0-1.0
f32 bb_noise_norm(u32 seed, f32 pos);
f32 bb_noise_norm2(u32 seed, vec2 pos);
f32 bb_noise_norm3(u32 seed, vec3 pos);
f32 bb_noise_norm4(u32 seed, vec4 pos);

// N-dimensional unit vector
f32 bb_noise_vec1(u32 seed, f32 pos);
vec2 bb_noise_vec2(u32 seed, vec2 pos);
vec3 bb_noise_vec3(u32 seed, vec3 pos);

// tiling = 0 disables tiling
f32 bb_noise_perlin1(u32 seed, f32 pos, u32 tiling);
f32 bb_noise_perlin2(u32 seed, vec2 pos, u32 tiling);
f32 bb_noise_perlin3(u32 seed, vec3 pos, u32 tiling);

f32 bb_noise_perlin_fractal1(u32 seed, f32 pos, u32 octaves, u32 tiling);
f32 bb_noise_perlin_fractal2(u32 seed, vec2 pos, u32 octaves, u32 tiling);
f32 bb_noise_perlin_fractal3(u32 seed, vec3 pos, u32 octaves, u32 tiling);

#endif // BB_MATH_H
