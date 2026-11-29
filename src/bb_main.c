#define SDL_MAIN_USE_CALLBACKS
#include <SDL3/SDL_main.h>

#define GLAD_GL_IMPLEMENTATION
#include "bb.h"
#include "bb_math.h"
#include "bb_world.h"
#include "bb_shader.h"

#include <stdio.h>
#include <stddef.h>

#define noise_w 16
#define noise_h 16

enum bb_button {
    bb_button_primary,
    bb_button_secondary,
    bb_button_up,
    bb_button_down,
    bb_button_left,
    bb_button_right,
    bb_button_forward,
    bb_button_back,
    bb_button_count
};

static SDL_Window* window = NULL;
static SDL_GLContext gl_context = NULL;

static u64 tick_prev = 0;
static f32 delta_time = 0.0f;
static u32 frame_count = 0;
static f32 print_timer = 0.0f;

static u32 window_width = 0;
static u32 window_height = 0;

static vec2 mouse_pos = {0};
static vec2 mouse_delta = {0};

static bool button_pressed[bb_button_count];
static bool button_released[bb_button_count];
static bool button_held[bb_button_count];

static gl_object block_shader = 0;
static struct bb_world world = {0};

static gl_object outline_shader = 0;
static struct bb_mesh outline = {0};

static gl_object crosshair_shader = 0;
static struct bb_mesh crosshair = {0};

static gl_object noise_shader = 0;
static gl_object noise_tex = 0;

static mat4 proj = {0};

static vec3 player_position = {0.0f, 66.0f, 0.0f};
static quat player_rotation = {1.0f, 0.0f, 0.0f, 0.0f};

static void bb_generate_noise_tex(void)
{
    struct color {
        u8 r, g, b, a;
    };

    u32* pixels = malloc(noise_w * noise_h * sizeof(*pixels));
    for (u32 y = 0; y < noise_h; ++y)
    {
        for (u32 x = 0; x < noise_w; ++x)
        {
            // stone texture
            u8 p = (u8)(128.0f + 64.0f * bb_noise_perlin2(42, (vec2){(f32)x / (noise_w / 4.0f), (f32)y / (noise_h / 4.0f)}, 4));

            pixels[y * noise_w + x] = *(u32*)&(struct color){p, p, p, 255};
        }
    }

    glGenTextures(1, &noise_tex);
    glBindTexture(GL_TEXTURE_2D, noise_tex);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, noise_w, noise_h, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    free(pixels);
}

static void bb_generate_outline(f32 thickness)
{
    f32 half_thickness = thickness * 0.5f;

    vec3 axis_dirs[3 * 3] = {
        {half_thickness, 0, 0}, {0, half_thickness, 0}, {0, 0, half_thickness},
        {0, half_thickness, 0}, {0, 0, half_thickness}, {half_thickness, 0, 0},
        {0, 0, half_thickness}, {half_thickness, 0, 0}, {0, half_thickness, 0},
    };

    static const vec3 lines[3 * 4 * 2] = {
        // x axis
        {0, 0, 0}, {1, 0, 0},
        {0, 1, 0}, {1, 1, 0},
        {0, 1, 1}, {1, 1, 1},
        {0, 0, 1}, {1, 0, 1},
        // y axis
        {0, 0, 0}, {0, 1, 0},
        {1, 0, 0}, {1, 1, 0},
        {1, 0, 1}, {1, 1, 1},
        {0, 0, 1}, {0, 1, 1},
        // z axis
        {0, 0, 0}, {0, 0, 1},
        {1, 0, 0}, {1, 0, 1},
        {1, 1, 0}, {1, 1, 1},
        {0, 1, 0}, {0, 1, 1},
    };

    vec3 vertices[3 * 4 * 8] = {0};
    usize vpos = 0;
    u32 indices[3 * 4 * 24] = {0};
    usize ipos = 0;

    for (u32 axis = 0; axis < 3; ++axis)
    {
        vec3 dir = axis_dirs[axis * 3 + 0];
        vec3 norm = axis_dirs[axis * 3 + 1];
        vec3 tan = axis_dirs[axis * 3 + 2];

        for (u32 line = 0; line < 4; ++line)
        {
            vec3 front = bb_vec3_add(lines[axis * 4 * 2 + line * 2 + 1], dir);
            vec3 back = bb_vec3_sub(lines[axis * 4 * 2 + line * 2 + 0], dir);

            vec3 front_top = bb_vec3_add(front, norm);
            vec3 front_bottom = bb_vec3_sub(front, norm);
            vec3 back_top = bb_vec3_add(back, norm);
            vec3 back_bottom = bb_vec3_sub(back, norm);

            vertices[vpos + 0] = bb_vec3_add(front_top, tan);
            vertices[vpos + 1] = bb_vec3_sub(front_top, tan);
            vertices[vpos + 2] = bb_vec3_add(front_bottom, tan);
            vertices[vpos + 3] = bb_vec3_sub(front_bottom, tan);
            vertices[vpos + 4] = bb_vec3_add(back_top, tan);
            vertices[vpos + 5] = bb_vec3_sub(back_top, tan);
            vertices[vpos + 6] = bb_vec3_add(back_bottom, tan);
            vertices[vpos + 7] = bb_vec3_sub(back_bottom, tan);

            // top
            indices[ipos +  0] = (u32)vpos + 0;
            indices[ipos +  1] = (u32)vpos + 1;
            indices[ipos +  2] = (u32)vpos + 5;
            indices[ipos +  3] = (u32)vpos + 5;
            indices[ipos +  4] = (u32)vpos + 4;
            indices[ipos +  5] = (u32)vpos + 0;
            // bottom
            indices[ipos +  6] = (u32)vpos + 2;
            indices[ipos +  7] = (u32)vpos + 6;
            indices[ipos +  8] = (u32)vpos + 7;
            indices[ipos +  9] = (u32)vpos + 7;
            indices[ipos + 10] = (u32)vpos + 3;
            indices[ipos + 11] = (u32)vpos + 2;
            // front
            indices[ipos + 12] = (u32)vpos + 0;
            indices[ipos + 13] = (u32)vpos + 4;
            indices[ipos + 14] = (u32)vpos + 6;
            indices[ipos + 15] = (u32)vpos + 6;
            indices[ipos + 16] = (u32)vpos + 2;
            indices[ipos + 17] = (u32)vpos + 0;
            // back
            indices[ipos + 18] = (u32)vpos + 1;
            indices[ipos + 19] = (u32)vpos + 3;
            indices[ipos + 20] = (u32)vpos + 7;
            indices[ipos + 21] = (u32)vpos + 7;
            indices[ipos + 22] = (u32)vpos + 5;
            indices[ipos + 23] = (u32)vpos + 1;

            vpos += 8;
            ipos += 24;
        }
    }

    glGenVertexArrays(1, &outline.vertex_array);
    glBindVertexArray(outline.vertex_array);

    glGenBuffers(1, &outline.vertex_buffer);
    glBindBuffer(GL_ARRAY_BUFFER, outline.vertex_buffer);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(f32), NULL);
    glEnableVertexAttribArray(0);

    glGenBuffers(1, &outline.index_buffer);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, outline.index_buffer);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    outline.index_count = 3 * 4 * 24;
}

static void bb_generate_crosshair(f32 length, f32 thickness)
{
    f32 half_length = length * 0.5f;
    f32 half_thickness = thickness * 0.5f;
    vec2 vertices[4 * 2] = {
        {-half_thickness, -half_length},
        { half_thickness, -half_length},
        { half_thickness,  half_length},
        {-half_thickness,  half_length},
        {-half_length, -half_thickness},
        { half_length, -half_thickness},
        { half_length,  half_thickness},
        {-half_length,  half_thickness},
    };

    static const u32 indices[6 * 2] = {
        0, 1, 2, 2, 3, 0,
        4, 5, 6, 6, 7, 4,
    };

    glGenVertexArrays(1, &crosshair.vertex_array);
    glBindVertexArray(crosshair.vertex_array);

    glGenBuffers(1, &crosshair.vertex_buffer);
    glBindBuffer(GL_ARRAY_BUFFER, crosshair.vertex_buffer);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(f32), NULL);
    glEnableVertexAttribArray(0);

    glGenBuffers(1, &crosshair.index_buffer);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, crosshair.index_buffer);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    crosshair.index_count = 6 * 2;
}

SDL_AppResult SDL_AppInit(void **appstate, int argc, char **argv)
{
    (void)appstate;
    (void)argc;
    (void)argv;

    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS))
    {
        printf("SDL_Init failed: %s\n", SDL_GetError());
        return 1;
    }
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);

    window = SDL_CreateWindow("Blocky Blocks", 800, 600,
        SDL_WINDOW_OPENGL |
        SDL_WINDOW_RESIZABLE |
        SDL_WINDOW_FULLSCREEN);
    if (window == NULL)
    {
        printf("SDL_CreateWindow failed: %s\n", SDL_GetError());
        return 1;
    }
    SDL_SetWindowRelativeMouseMode(window, true);

    gl_context = SDL_GL_CreateContext(window);
    if (gl_context == NULL)
    {
        printf("SDL_CreateWindow failed: %s\n", SDL_GetError());
        return 1;
    }

    if (!gladLoadGL((GLADloadfunc)SDL_GL_GetProcAddress))
    {
        printf("GLADloadfunc failed: %s\n", SDL_GetError());
        return 1;
    }

    block_shader = bb_shader_load("shaders/blocks.glsl");
    world = bb_world_create(8, 8);

    outline_shader = bb_shader_load("shaders/outline.glsl");
    bb_generate_outline(0.015f);

    crosshair_shader = bb_shader_load("shaders/crosshair.glsl");
    bb_generate_crosshair(0.06f, 0.0065f);

    noise_shader = bb_shader_load("shaders/noise.glsl");
    bb_generate_noise_tex();

    proj = bb_mat4_identity();
    {
        int width, height;
        SDL_GetWindowSize(window, &width, &height);
        proj = bb_mat4_perspective((f32)width / (f32)height, 3.14f / 2.0f, 0.1f, 100.0f);
        glViewport(0, 0, width, height);
    }

    tick_prev = SDL_GetPerformanceCounter();

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event* event)
{
    (void)appstate;

    switch (event->type)
    {
    case SDL_EVENT_QUIT:
        return SDL_APP_SUCCESS;
    case SDL_EVENT_WINDOW_RESIZED:
        window_width = (u32)event->window.data1;
        window_height = (u32)event->window.data2;
        proj = bb_mat4_perspective((f32)window_width / (f32)window_height, 3.14f / 2.0f, 0.1f, 100.0f);
        glViewport(0, 0, (GLint)window_width, (GLint)window_height);
        break;
    case SDL_EVENT_MOUSE_MOTION:
        mouse_pos = (vec2){event->motion.x, event->motion.y};
        mouse_delta.x += event->motion.xrel;
        mouse_delta.y += event->motion.yrel;
        break;
    case SDL_EVENT_KEY_DOWN:
    case SDL_EVENT_KEY_UP:
    case SDL_EVENT_MOUSE_BUTTON_DOWN:
    case SDL_EVENT_MOUSE_BUTTON_UP:
    {
        enum bb_button button = bb_button_count;
        if (event->type == SDL_EVENT_KEY_DOWN || event->type == SDL_EVENT_KEY_UP)
        {
            switch (event->key.key)
            {
                case SDLK_SPACE: button = bb_button_up; break;
                case SDLK_LSHIFT: button = bb_button_down; break;
                case SDLK_A: button = bb_button_left; break;
                case SDLK_D: button = bb_button_right; break;
                case SDLK_W: button = bb_button_forward; break;
                case SDLK_S: button = bb_button_back; break;
            }
        }
        else if (event->type == SDL_EVENT_MOUSE_BUTTON_DOWN || event->type == SDL_EVENT_MOUSE_BUTTON_UP)
        {
            switch (event->button.button)
            {
                case SDL_BUTTON_LEFT: button = bb_button_primary; break;
                case SDL_BUTTON_RIGHT: button = bb_button_secondary; break;
            }
        }
        if (button != bb_button_count)
        {
            if (event->type == SDL_EVENT_KEY_DOWN || event->type == SDL_EVENT_MOUSE_BUTTON_DOWN)
            {
                button_pressed[button] = true;
                button_held[button] = true;
            }
            else
            {
                button_released[button] = true;
                button_held[button] = false;
            }
        }
        break;
    }
    }

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void *appstate)
{
    (void)appstate;

    u64 tick_current = SDL_GetPerformanceCounter();
    delta_time = (f32)(tick_current - tick_prev) / (f32)SDL_GetPerformanceFrequency();
    tick_prev = tick_current;

    ++frame_count;
    print_timer += delta_time;
    if (print_timer > 1.0f)
    {
        printf("Frame time: %fms\n", print_timer / (f32)frame_count * 1.e3f);
        print_timer -= 1.0f;
    }

    if (mouse_delta.x != 0.0f || mouse_delta.y != 0.0f)
    {
        f32 speed = 0.003f;
        quat rot_x = bb_quat_from_axis_angle((vec3){0.0f, -1.0f, 0.0f}, mouse_delta.x * speed);
        quat rot_y = bb_quat_from_axis_angle((vec3){-1.0f, 0.0f, 0.0f}, mouse_delta.y * speed);
        player_rotation = bb_quat_mul(rot_x, bb_quat_mul(player_rotation, rot_y));
    }

    vec3 movement = {0};
    movement.x += button_held[bb_button_right] - button_held[bb_button_left];
    movement.y += button_held[bb_button_up] - button_held[bb_button_down];
    movement.z += button_held[bb_button_back] - button_held[bb_button_forward];

    if (movement.x != 0.0f || movement.y != 0.0f || movement.z != 0.0f)
    {
        vec3 rotated = bb_quat_rotate_vec3(player_rotation, (vec3){movement.x, 0.0f, movement.z});
        vec3 dir = bb_vec3_normalize((vec3){rotated.x, movement.y, rotated.z});
        vec3 delta = bb_vec3_mul(dir, 10.0f * delta_time);
        player_position = bb_vec3_add(player_position, delta);
    }

    vec3 dir = bb_quat_rotate_vec3(player_rotation, (vec3){0.0f, 0.0f, -1.0f});
    struct bb_world_raycast_hit cast;
    bool facing_block = bb_world_raycast(&world, (struct bb_ray){player_position, dir}, &cast);

    if (button_pressed[bb_button_primary] && facing_block)
    {
        struct bb_block* block = bb_world_get(&world, cast.x, cast.y, cast.z);
        if (block != NULL)
        {
            block->type = bb_block_air;
            bb_world_update(&world, cast.x, cast.y, cast.z);
        }
    }

    if (button_pressed[bb_button_secondary] && facing_block && cast.face != bb_face_inside)
    {
        i32 x = cast.x;
        i32 y = cast.y;
        i32 z = cast.z;
        switch (cast.face)
        {
            case bb_face_top:    y += 1; break;
            case bb_face_bottom: y -= 1; break;
            case bb_face_right:  x += 1; break;
            case bb_face_left:   x -= 1; break;
            case bb_face_front:  z -= 1; break;
            case bb_face_back:   z += 1; break;
            case bb_face_inside: break;
        }
        struct bb_block* block = bb_world_get(&world, x, y, z);
        if (block != NULL)
        {
            block->type = bb_block_grass;
            bb_world_update(&world, x, y, z);
        }
    }

    glClearColor(0.1f, 0.3f, 0.3f, 1.0f);
    glClearDepth(1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    mat4 view = bb_mat4_view(player_position, player_rotation);

    glUseProgram(block_shader);

    glEnable(GL_CULL_FACE);
    glEnable(GL_DEPTH_TEST);

    glUniform1i(glGetUniformLocation(block_shader, "u_tex"), 0);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, world.textures);

    glUniformMatrix4fv(glGetUniformLocation(block_shader, "u_proj"), 1, false, (f32*)&proj);
    glUniformMatrix4fv(glGetUniformLocation(block_shader, "u_view"), 1, false, (f32*)&view);

    for (usize world_z = 0; world_z < world.depth; ++world_z)
    {
        for (usize world_x = 0; world_x < world.width; ++world_x)
        {
            mat4 model = bb_mat4_identity();
            glUniformMatrix4fv(glGetUniformLocation(block_shader, "u_model"), 1, false, (f32*)&model);

            struct bb_mesh* chunk_mesh = &world.chunk_meshes[world_z * world.width + world_x];

            glBindVertexArray(chunk_mesh->vertex_array);
            glDrawElements(GL_TRIANGLES, (GLint)chunk_mesh->index_count, GL_UNSIGNED_INT, NULL);
        }
    }

    if (facing_block)
    {
        glUseProgram(outline_shader);

        glUniformMatrix4fv(glGetUniformLocation(outline_shader, "u_proj"), 1, false, (f32*)&proj);
        glUniformMatrix4fv(glGetUniformLocation(outline_shader, "u_view"), 1, false, (f32*)&view);

        mat4 model = bb_mat4_identity();
        model.w = (vec4){(f32)cast.x, (f32)cast.y, (f32)cast.z, 1.0f};
        glUniformMatrix4fv(glGetUniformLocation(outline_shader, "u_model"), 1, false, (f32*)&model);

        glBindVertexArray(outline.vertex_array);
        glDrawElements(GL_TRIANGLES, (GLint)outline.index_count, GL_UNSIGNED_INT, NULL);
    }

    {
        glUseProgram(crosshair_shader);
        glDisable(GL_DEPTH_TEST);

        glUniform1f(glGetUniformLocation(crosshair_shader, "u_aspect"), (f32)window_width / (f32)window_height);

        glBindVertexArray(crosshair.vertex_array);
        glDrawElements(GL_TRIANGLES, (GLint)crosshair.index_count, GL_UNSIGNED_INT, NULL);
    }

    {
        glUseProgram(noise_shader);

        glDisable(GL_CULL_FACE);
        glDisable(GL_DEPTH_TEST);

        glUniform1i(glGetUniformLocation(noise_shader, "u_tex"), 0);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, noise_tex);

        glUniformMatrix4fv(glGetUniformLocation(noise_shader, "u_proj"), 1, false, (f32*)&proj);
        glUniformMatrix4fv(glGetUniformLocation(noise_shader, "u_view"), 1, false, (f32*)&view);

        mat4 model = bb_mat4_identity();
        model.x.x = 2.0f;
        model.y.y = 2.0f;
        model.w.y = 66.0f;
        model.w.z = -2.0f;
        glUniformMatrix4fv(glGetUniformLocation(noise_shader, "u_model"), 1, false, (f32*)&model);

        glDrawArrays(GL_TRIANGLES, 0, 6);
    }

    SDL_GL_SwapWindow(window);

    mouse_delta = (vec2){0};
    memset(button_pressed, 0, sizeof(button_pressed));
    memset(button_released, 0, sizeof(button_released));
    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void *appstate, SDL_AppResult result)
{
    (void)appstate;
    (void)result;
}
