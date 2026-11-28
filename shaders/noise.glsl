begin_vertex_shader

#version 330

out vec2 frag_uv;

uniform mat4 u_proj;
uniform mat4 u_view;
uniform mat4 u_model;

const vec2[] verts = vec2[](
    vec2(0, 0),
    vec2(1, 0),
    vec2(1, 1),
    vec2(1, 1),
    vec2(0, 1),
    vec2(0, 0)
);

void main()
{
    frag_uv = verts[gl_VertexID];
    gl_Position =
        u_proj *
        u_view *
        u_model *
        vec4(verts[gl_VertexID] - vec2(0.5), 0.0, 1.0);
}

end_vertex_shader
begin_fragment_shader

#version 330

in vec2 frag_uv;

layout (location = 0) out vec4 out_color;

uniform sampler2D u_tex;

void main()
{
    out_color = texture(u_tex, frag_uv);
}

end_fragment_shader
