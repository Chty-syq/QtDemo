#version 330 core

uniform mat4 view;
uniform mat4 projection;

out vec3 near_point;
out vec3 far_point;

vec3 plane[6] = vec3[](
    vec3(1, 1, 0), vec3(-1, -1, 0), vec3(-1, 1, 0),
    vec3(-1, -1, 0), vec3(1, 1, 0), vec3(1, -1, 0)
);

vec3 unproject(vec3 point) {
    vec4 res = inverse(view) * inverse(projection) * vec4(point, 1.0);
    return res.xyz / res.w;
}

void main() {
    vec3 vPosition = plane[gl_VertexID].xyz;
    near_point = unproject(vec3(vPosition.xy, 0.0));
    far_point = unproject(vec3(vPosition.xy, 1.0));
    gl_Position = vec4(vPosition, 1.0);
}
