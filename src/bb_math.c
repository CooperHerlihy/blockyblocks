#include "bb_math.h"

#include <math.h>

f32 bb_vec2_length(vec2 v)
{
    return sqrtf(bb_vec2_dot(v, v));
}

vec2 bb_vec2_normalize(vec2 v)
{
    return bb_vec2_div(v, bb_vec2_length(v));
}

f32 bb_vec2_cross(vec2 l, vec2 r)
{
    return l.x * r.y - l.y * r.x;
}

f32 bb_vec3_length(vec3 v)
{
    return sqrtf(bb_vec3_dot(v, v));
}

vec3 bb_vec3_normalize(vec3 v)
{
    return bb_vec3_div(v, bb_vec3_length(v));
}

vec3 bb_vec3_cross(vec3 l, vec3 r)
{
    return (vec3){l.y * r.z - l.z * r.y, l.z * r.x - l.x * r.z, l.x * r.y - l.y * r.x};
}

f32 bb_vec4_length(vec4 v)
{
    return sqrtf(bb_vec4_dot(v, v));
}

vec4 bb_vec4_normalize(vec4 v)
{
    return bb_vec4_div(v, bb_vec4_length(v));
}

mat2 bb_mat2_identity(void)
{
    return (mat2){{1.0f, 0.0f}, {0.0f, 1.0f}};
}

mat2 bb_mat2_add(mat2 l, mat2 r)
{
    return (mat2){bb_vec2_add(l.x, r.x), bb_vec2_add(l.y, r.y)};
}

mat2 bb_mat2_sub(mat2 l, mat2 r)
{
    return (mat2){bb_vec2_sub(l.x, r.x), bb_vec2_sub(l.y, r.y)};
}

mat2 bb_mat2_mul(mat2 l, mat2 r)
{
    return (mat2){
        (vec2){l.x.x * r.x.x + l.y.x * r.x.y, l.x.y * r.x.x + l.y.y * r.x.y},
        (vec2){l.x.x * r.y.x + l.y.x * r.y.y, l.x.y * r.y.x + l.y.y * r.y.y},
    };
}

vec2 bb_mat2_mul_vec(mat2 l, vec2 r)
{
    return (vec2){l.x.x * r.x + l.y.x * r.y, l.x.y * r.x + l.y.y * r.y};
}

mat2 bb_mat2_mul_scalar(mat2 l, f32 r)
{
    return (mat2){bb_vec2_mul(l.x, r), bb_vec2_mul(l.y, r)};
}

mat2 bb_mat2_div_scalar(mat2 l, f32 r)
{
    return (mat2){bb_vec2_div(l.x, r), bb_vec2_div(l.y, r)};
}

mat3 bb_mat3_identity(void)
{
    return (mat3){{1.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 1.0f}};
}

mat3 bb_mat3_add(mat3 l, mat3 r)
{
    return (mat3){bb_vec3_add(l.x, r.x), bb_vec3_add(l.y, r.y), bb_vec3_add(l.z, r.z)};
}

mat3 bb_mat3_sub(mat3 l, mat3 r)
{
    return (mat3){bb_vec3_sub(l.x, r.x), bb_vec3_sub(l.y, r.y), bb_vec3_sub(l.z, r.z)};
}

mat3 bb_mat3_mul(mat3 l, mat3 r)
{
    return (mat3){
        (vec3){
            l.x.x * r.x.x + l.y.x * r.x.y + l.z.x * r.x.z,
            l.x.y * r.x.x + l.y.y * r.x.y + l.z.y * r.x.z,
            l.x.z * r.x.x + l.y.z * r.x.y + l.z.z * r.x.z,
        },
        (vec3){
            l.x.x * r.y.x + l.y.x * r.y.y + l.z.x * r.y.z,
            l.x.y * r.y.x + l.y.y * r.y.y + l.z.y * r.y.z,
            l.x.z * r.y.x + l.y.z * r.y.y + l.z.z * r.y.z,
        },
        (vec3){
            l.x.x * r.z.x + l.y.x * r.z.y + l.z.x * r.z.z,
            l.x.y * r.z.x + l.y.y * r.z.y + l.z.y * r.z.z,
            l.x.z * r.z.x + l.y.z * r.z.y + l.z.z * r.z.z,
        },
    };
}

vec3 bb_mat3_mul_vec(mat3 l, vec3 r)
{
    return (vec3){
        l.x.x * r.x + l.y.x * r.y + l.z.x * r.z,
        l.x.y * r.x + l.y.y * r.y + l.z.y * r.z,
        l.x.z * r.x + l.y.z * r.y + l.z.z * r.z,
    };
}

mat3 bb_mat3_mul_scalar(mat3 l, f32 r)
{
    return (mat3){bb_vec3_mul(l.x, r), bb_vec3_mul(l.y, r), bb_vec3_mul(l.z, r)};
}

mat3 bb_mat3_div_scalar(mat3 l, f32 r)
{
    return (mat3){bb_vec3_div(l.x, r), bb_vec3_div(l.y, r), bb_vec3_div(l.z, r)};
}

mat4 bb_mat4_identity(void)
{
    return (mat4){
        {1.0f, 0.0f, 0.0f, 0.0f},
        {0.0f, 1.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, 1.0f, 0.0f},
        {0.0f, 0.0f, 0.0f, 1.0f},
    };
}

mat4 bb_mat4_add(mat4 l, mat4 r)
{
    return (mat4){
        bb_vec4_add(l.x, r.x),
        bb_vec4_add(l.y, r.y),
        bb_vec4_add(l.z, r.z),
        bb_vec4_add(l.w, r.w),
    };
}

mat4 bb_mat4_sub(mat4 l, mat4 r)
{
    return (mat4){
        bb_vec4_sub(l.x, r.x),
        bb_vec4_sub(l.y, r.y),
        bb_vec4_sub(l.z, r.z),
        bb_vec4_sub(l.w, r.w),
    };
}

mat4 bb_mat4_mul(mat4 l, mat4 r)
{
    return (mat4){
        (vec4){
            l.x.x * r.x.x + l.y.x * r.x.y + l.z.x * r.x.z + l.w.x * r.x.w,
            l.x.y * r.x.x + l.y.y * r.x.y + l.z.y * r.x.z + l.w.y * r.x.w,
            l.x.z * r.x.x + l.y.z * r.x.y + l.z.z * r.x.z + l.w.z * r.x.w,
            l.x.w * r.x.x + l.y.w * r.x.y + l.z.w * r.x.z + l.w.w * r.x.w,
        },
        (vec4){
            l.x.x * r.y.x + l.y.x * r.y.y + l.z.x * r.y.z + l.w.x * r.y.w,
            l.x.y * r.y.x + l.y.y * r.y.y + l.z.y * r.y.z + l.w.y * r.y.w,
            l.x.z * r.y.x + l.y.z * r.y.y + l.z.z * r.y.z + l.w.z * r.y.w,
            l.x.w * r.y.x + l.y.w * r.y.y + l.z.w * r.y.z + l.w.w * r.y.w,
        },
        (vec4){
            l.x.x * r.z.x + l.y.x * r.z.y + l.z.x * r.z.z + l.w.x * r.z.w,
            l.x.y * r.z.x + l.y.y * r.z.y + l.z.y * r.z.z + l.w.y * r.z.w,
            l.x.z * r.z.x + l.y.z * r.z.y + l.z.z * r.z.z + l.w.z * r.z.w,
            l.x.w * r.z.x + l.y.w * r.z.y + l.z.w * r.z.z + l.w.w * r.z.w,
        },
        (vec4){
            l.x.x * r.w.x + l.y.x * r.w.y + l.z.x * r.w.z + l.w.x * r.w.w,
            l.x.y * r.w.x + l.y.y * r.w.y + l.z.y * r.w.z + l.w.y * r.w.w,
            l.x.z * r.w.x + l.y.z * r.w.y + l.z.z * r.w.z + l.w.z * r.w.w,
            l.x.w * r.w.x + l.y.w * r.w.y + l.z.w * r.w.z + l.w.w * r.w.w,
        },
    };
}

vec4 bb_mat4_mul_vec(mat4 l, vec4 r)
{
    return (vec4){
        l.x.x * r.x + l.y.x * r.y + l.z.x * r.z + l.w.x * r.w,
        l.x.y * r.x + l.y.y * r.y + l.z.y * r.z + l.w.y * r.w,
        l.x.z * r.x + l.y.z * r.y + l.z.z * r.z + l.w.z * r.w,
        l.x.w * r.x + l.y.w * r.y + l.z.w * r.z + l.w.w * r.w,
    };
}

mat4 bb_mat4_mul_scalar(mat4 l, f32 r)
{
    return (mat4){
        bb_vec4_mul(l.x, r),
        bb_vec4_mul(l.y, r),
        bb_vec4_mul(l.z, r),
        bb_vec4_mul(l.w, r),
    };
}

mat4 bb_mat4_div_scalar(mat4 l, f32 r)
{
    return (mat4){
        bb_vec4_div(l.x, r),
        bb_vec4_div(l.y, r),
        bb_vec4_div(l.z, r),
        bb_vec4_div(l.w, r),
    };
}

f32 bb_quat_length(quat q)
{
    return sqrtf(q.r * q.r + q.i * q.i + q.j * q.j + q.k * q.k);
}

quat bb_quat_normalize(quat q)
{
    f32 len = bb_quat_length(q);
    return (quat){q.r / len, q.i / len, q.j / len, q.k / len};
}

quat bb_quat_from_axis_angle(vec3 axis, f32 angleRad)
{
    f32 half = angleRad * 0.5f;
    f32 s = sinf(half);
    return (quat){cosf(half), axis.x * s, axis.y * s, axis.z * s};
}

quat bb_quat_from_difference(vec3 a, vec3 b)
{
    vec3 half = bb_vec3_normalize(bb_vec3_add(a, b));
    f32 r = bb_vec3_dot(a, half);
    return bb_quat_normalize((quat){r, a.y * half.z - a.z * half.y, a.z * half.x - a.x * half.z, a.x * half.y - a.y * half.x});
}

vec3 bb_quat_rotate_vec3(quat q, vec3 v)
{
    quat c = bb_quat_conjugate(q);
    quat p = (quat){0.0f, v.x, v.y, v.z};
    quat t = bb_quat_mul(bb_quat_mul(q, p), c);
    return (vec3){t.i, t.j, t.k};
}

vec4 bb_quat_rotate_vec4(quat q, vec4 v)
{
    quat c = bb_quat_conjugate(q);
    quat p = (quat){0.0f, v.x, v.y, v.z};
    quat t = bb_quat_mul(bb_quat_mul(q, p), c);
    return (vec4){t.i, t.j, t.k, v.w};
}

mat3 bb_quat_rotate_mat3(quat q, mat3 m)
{
    return (mat3){
        bb_quat_rotate_vec3(q, m.x),
        bb_quat_rotate_vec3(q, m.y),
        bb_quat_rotate_vec3(q, m.z),
    };
}

mat4 bb_quat_rotate_mat4(quat q, mat4 m)
{
    return (mat4){
        bb_quat_rotate_vec4(q, m.x),
        bb_quat_rotate_vec4(q, m.y),
        bb_quat_rotate_vec4(q, m.z),
        bb_quat_rotate_vec4(q, m.w),
    };
}

mat4 bb_mat4_perspective(f32 aspect, f32 fovRad, f32 nearPlane, f32 farPlane)
{
    f32 f = 1.0f / tanf(fovRad * 0.5f);
    return (mat4){
        (vec4){f / aspect, 0.0f, 0.0f, 0.0f},
        (vec4){0.0f, f, 0.0f, 0.0f},
        (vec4){0.0f, 0.0f, (farPlane + nearPlane) / (nearPlane - farPlane), -1.0f},
        (vec4){0.0f, 0.0f, (2.0f * farPlane * nearPlane) / (nearPlane - farPlane), 0.0f},
    };
}

mat4 bb_mat4_view(vec3 position, quat rotation)
{
    mat4 ret = {0};
    ret.x.x = 1.0f;
    ret.y.y = 1.0f;
    ret.z.z = 1.0f;
    ret.w = (vec4){-position.x, -position.y, -position.z, 1.0f};
    ret = bb_quat_rotate_mat4(bb_quat_conjugate(rotation), ret);
    return ret;
}

vec3 bb_ray_at(struct bb_ray ray, f32 t)
{
    return bb_vec3_add(ray.pos, bb_vec3_mul(ray.dir, t));
}

struct bb_plane bb_plane_from_point(vec3 norm, vec3 point)
{
    return (struct bb_plane){norm, bb_vec3_dot(norm, point)};
}

bool bb_box_contains_point(struct bb_box box, vec3 point)
{
    return point.x >= box.begin.x && point.x <= box.end.x
        && point.y >= box.begin.y && point.y <= box.end.y
        && point.z >= box.begin.z && point.z <= box.end.z;
}

bool bb_raycast_plane(struct bb_ray ray, struct bb_plane plane, struct bb_raycast* cast)
{
    f32 denom = bb_vec3_dot(plane.norm, ray.dir);
    if (denom == 0.0f)
        return false;

    f32 t = (plane.d - bb_vec3_dot(plane.norm, ray.pos)) / denom;
    if (t < 0.0f)
        return false;

    cast->t = t;
    cast->norm = plane.norm;
    return true;
}

bool bb_raycast_box(struct bb_ray ray, struct bb_box box, struct bb_raycast* cast)
{
    if (box.begin.x > box.end.x ||
        box.begin.y > box.end.y ||
        box.begin.z > box.end.z)
        return false;

    f32 hits[6] = {
        (box.begin.x - ray.pos.x) / ray.dir.x,
        (box.begin.y - ray.pos.y) / ray.dir.y,
        (box.begin.z - ray.pos.z) / ray.dir.z,
        (box.end.x - ray.pos.x) / ray.dir.x,
        (box.end.y - ray.pos.y) / ray.dir.y,
        (box.end.z - ray.pos.z) / ray.dir.z,
    };

    static const vec3 norms[6] = {
        { 1.0f,  0.0f,  0.0f},
        { 0.0f,  1.0f,  0.0f},
        { 0.0f,  0.0f,  1.0f},
        {-1.0f,  0.0f,  0.0f},
        { 0.0f, -1.0f,  0.0f},
        { 0.0f,  0.0f, -1.0f},
    };

    cast->t = INFINITY;
    for (u32 i = 0; i < 6; ++i)
    {
        if (hits[i] < 0.0f)
            continue;

        if (!bb_box_contains_point(box, bb_ray_at(ray, hits[i])))
            continue;

        if (hits[i] < cast->t)
        {
            cast->t = hits[i];
            cast->norm = norms[i];
        }
    }
    return cast->t != INFINITY;
}

f32 bb_lerp(f32 a, f32 b, f32 t)
{
    return a + (b - a) * t;
}

f32 bb_lerp_smooth(f32 a, f32 b, f32 t)
{
    return bb_lerp(a, b, t * t * (3 - 2 * t));
}

f32 bb_lerp_smooth_quintic(f32 a, f32 b, f32 t)
{
    return bb_lerp(a, b, t * t * t * (t * (t * 6 - 15) + 10));
}

u32 bb_noise(u32 seed, u32 pos)
{
    u32 ret = (pos + seed * 725937977u + 384521713u) * 955740521u;
    ret ^= ret >> 13;
    ret *= 725937977u;
    ret ^= ret >> 7;
    ret *= 358166231u;
    ret ^= ret >> 11;
    return ret;
}

u32 bb_noise2(u32 seed, u32 x, u32 y)
{
    return bb_noise(seed, x ^ y * 425537443u);
}

u32 bb_noise3(u32 seed, u32 x, u32 y, u32 z)
{
    return bb_noise(seed, x ^ y * 425537443u ^ z * 2686878437u);
}

u32 bb_noise4(u32 seed, u32 x, u32 y, u32 z, u32 w)
{
    return bb_noise(seed, x ^ y * 425537443u ^ z * 2686878437u ^ w * 1860098351u);
}

f32 bb_noise_norm(u32 seed, f32 pos)
{
    return (f32)(bb_noise(seed, *(u32*)&pos)) / (f32)UINT32_MAX;
}

f32 bb_noise_norm2(u32 seed, vec2 pos)
{
    return (f32)(bb_noise2(seed, *(u32*)&pos.x, *(u32*)&pos.y)) / (f32)UINT32_MAX;
}

f32 bb_noise_norm3(u32 seed, vec3 pos)
{
    return (f32)(bb_noise3(seed, *(u32*)&pos.x, *(u32*)&pos.y, *(u32*)&pos.z)) / (f32)UINT32_MAX;
}

f32 bb_noise_norm4(u32 seed, vec4 pos)
{
    return (f32)(bb_noise4(seed, *(u32*)&pos.x, *(u32*)&pos.y, *(u32*)&pos.z, *(u32*)&pos.w)) / (f32)UINT32_MAX;
}

f32 bb_noise_vec1(u32 seed, f32 pos)
{
    return bb_noise_norm(seed, pos) * 2.0f - 1.0f;
}

vec2 bb_noise_vec2(u32 seed, vec2 pos)
{
    f32 t = 2.0f * 3.14159f * bb_noise_norm2(seed, pos);
    return (vec2){cosf(t), sinf(t)};
}

vec3 bb_noise_vec3(u32 seed, vec3 pos)
{
    f32 t = 2.0f * 3.14159f * bb_noise_norm3(seed, pos);
    f32 z = 2.0f * bb_noise_norm3(seed + 744165167, pos) - 1.0f;
    f32 r = sqrtf(1 - z * z);
    return (vec3){r * cosf(t), r * sinf(t), z};
}

f32 bb_noise_perlin1(u32 seed, f32 pos, u32 tiling)
{
    if (tiling != 0)
        pos = fmodf(pos, (f32)tiling);

    f32 floor = floorf(pos);
    f32 ceil = (u32)floor + 1 == tiling ? 0.0f : floor + 1.0f;

    return bb_lerp_smooth_quintic(
        bb_noise_vec1(seed, floor) * (pos - floor),
        bb_noise_vec1(seed, ceil) * (pos - (floor + 1.0f)),
        pos - floor);
}

f32 bb_noise_perlin2(u32 seed, vec2 pos, u32 tiling)
{
    if (tiling != 0)
    {
        pos.x = fmodf(pos.x, (f32)tiling);
        pos.y = fmodf(pos.y, (f32)tiling);
    }

    vec2 floor = {floorf(pos.x), floorf(pos.y)};
    vec2 ceil = {
        (u32)floor.x + 1 == tiling ? 0.0f : floor.x + 1.0f,
        (u32)floor.y + 1 == tiling ? 0.0f : floor.y + 1.0f
    };

    return bb_lerp_smooth_quintic(
        bb_lerp_smooth_quintic(
            bb_vec2_dot(
                bb_noise_vec2(seed, (vec2){floor.x, floor.y}),
                (vec2){pos.x - floor.x, pos.y - floor.y}
            ),
            bb_vec2_dot(
                bb_noise_vec2(seed, (vec2){ceil.x, floor.y}),
                (vec2){pos.x - (floor.x + 1.0f), pos.y - floor.y}
            ),
            pos.x - floor.x),
        bb_lerp_smooth_quintic(
            bb_vec2_dot(
                bb_noise_vec2(seed, (vec2){floor.x, ceil.y}),
                (vec2){pos.x - floor.x, pos.y - (floor.y + 1.0f)}
            ),
            bb_vec2_dot(
                bb_noise_vec2(seed, (vec2){ceil.x, ceil.y}),
                (vec2){pos.x - (floor.x + 1.0f), pos.y - (floor.y + 1.0f)}
            ),
            pos.x - floor.x),
        pos.y - floor.y);
}

f32 bb_noise_perlin3(u32 seed, vec3 pos, u32 tiling)
{
    if (tiling != 0)
    {
        pos.x = fmodf(pos.x, (f32)tiling);
        pos.y = fmodf(pos.y, (f32)tiling);
        pos.z = fmodf(pos.z, (f32)tiling);
    }

    vec3 floor = {floorf(pos.x), floorf(pos.y), floorf(pos.z)};
    vec3 ceil = {
        (u32)floor.x + 1 == tiling ? 0.0f : floor.x + 1.0f,
        (u32)floor.y + 1 == tiling ? 0.0f : floor.y + 1.0f,
        (u32)floor.z + 1 == tiling ? 0.0f : floor.z + 1.0f,
    };

    return bb_lerp_smooth_quintic(
        bb_lerp_smooth_quintic(
            bb_lerp_smooth_quintic(
                bb_vec3_dot(
                    bb_noise_vec3(seed, (vec3){floor.x, floor.y, floor.z}),
                    (vec3){pos.x - floor.x, pos.y - floor.y, pos.z - floor.z}
                ),
                bb_vec3_dot(
                    bb_noise_vec3(seed, (vec3){ceil.x, floor.y, floor.z}),
                    (vec3){pos.x - (floor.x + 1.0f), pos.y - floor.y, pos.z - floor.z}
                ),
                pos.x - floor.x),
            bb_lerp_smooth_quintic(
                bb_vec3_dot(
                    bb_noise_vec3(seed, (vec3){floor.x, ceil.y, floor.z}),
                    (vec3){pos.x - floor.x, pos.y - (floor.y + 1.0f), pos.z - floor.z}
                ),
                bb_vec3_dot(
                    bb_noise_vec3(seed, (vec3){ceil.x, ceil.y, floor.z}),
                    (vec3){pos.x - (floor.x + 1.0f), pos.y - (floor.y + 1.0f), pos.z - floor.z}
                ),
                pos.x - floor.x),
            pos.y - floor.y),
        bb_lerp_smooth_quintic(
            bb_lerp_smooth_quintic(
                bb_vec3_dot(
                    bb_noise_vec3(seed, (vec3){floor.x, floor.y, ceil.z}),
                    (vec3){pos.x - floor.x, pos.y - floor.y, pos.z - (floor.z + 1.0f)}
                ),
                bb_vec3_dot(
                    bb_noise_vec3(seed, (vec3){ceil.x, floor.y, ceil.z}),
                    (vec3){pos.x - (floor.x + 1.0f), pos.y - floor.y, pos.z - (floor.z + 1.0f)}
                ),
                pos.x - floor.x),
            bb_lerp_smooth_quintic(
                bb_vec3_dot(
                    bb_noise_vec3(seed, (vec3){floor.x, ceil.y, ceil.z}),
                    (vec3){pos.x - floor.x, pos.y - (floor.y + 1.0f), pos.z - (floor.z + 1.0f)}
                ),
                bb_vec3_dot(
                    bb_noise_vec3(seed, (vec3){ceil.x, ceil.y, ceil.z}),
                    (vec3){pos.x - (floor.x + 1.0f), pos.y - (floor.y + 1.0f), pos.z - (floor.z + 1.0f)}
                ),
                pos.x - floor.x),
            pos.y - floor.y),
        pos.z - floor.z);
}

f32 bb_noise_perlin_fractal1(u32 seed, f32 pos, u32 octaves, u32 tiling)
{
    f32 ret = 0.0f;
    f32 factor = 1.0f;
    for (u32 i = 0; i < octaves; ++i)
    {
        ret += factor * bb_noise_perlin1(seed, pos, tiling);
        factor *= 0.5f;
        pos *= 2.0f;
        tiling *= 2;
    }
    return ret;
}

f32 bb_noise_perlin_fractal2(u32 seed, vec2 pos, u32 octaves, u32 tiling)
{
    f32 ret = 0.0f;
    f32 factor = 1.0f;
    for (u32 i = 0; i < octaves; ++i)
    {
        ret += factor * bb_noise_perlin2(seed, pos, tiling);
        factor *= 0.5f;
        pos = bb_vec2_mul(pos, 2.0f);
        tiling *= 2;
        seed += 3304128511;
    }
    return ret;
}

f32 bb_noise_perlin_fractal3(u32 seed, vec3 pos, u32 octaves, u32 tiling)
{
    f32 ret = 0.0f;
    f32 factor = 1.0f;
    for (u32 i = 0; i < octaves; ++i)
    {
        ret += factor * bb_noise_perlin3(seed, pos, tiling);
        factor *= 0.5f;
        pos = bb_vec3_mul(pos, 2.0f);
        tiling *= 2;
    }
    return ret;
}
