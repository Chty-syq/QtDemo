#version 330 core

in vec3 near_point;
in vec3 far_point;
out vec4 color;

uniform mat4 view;
uniform mat4 projection;

vec4 grid(vec3 fragPos3D, float scale) {
    vec2 coord = fragPos3D.xz * scale; // use the scale variable to set the distance between the lines
    vec2 derivative = fwidth(coord);
    vec2 grid = abs(fract(coord - 0.5) - 0.5) / derivative;
    float line = min(grid.x, grid.y);
    float minimumz = min(derivative.y, 1);
    float minimumx = min(derivative.x, 1);

    vec2 big_coord = fragPos3D.xz * 0.1; // use the scale variable to set the distance between the lines
    vec2 big_derivative = fwidth(big_coord);
    vec2 big_grid = abs(fract(big_coord - 0.5) - 0.5) / big_derivative;
    float big_line = min(big_grid.x, big_grid.y);

    vec4 color = mix(vec4(0.5, 0.5, 0.5, 1.0 - min(line, 1.0)), vec4(0.5, 0.5, 0.5, 1.0 - min(big_line, 1.0)), 0.5);
    //vec4 color = vec4(0.5, 0.5, 0.5, 1.0 - min(line, 1.0)) + vec4(0.5, 0.5, 0.5, 1.0 - min(big_line, 1.0));
    // z axis
    if(fragPos3D.x > -minimumx && fragPos3D.x < minimumx)
    color.z = 1.0;
    // x axis
    if(fragPos3D.z > -minimumz && fragPos3D.z < minimumz)
    color.x = 1.0;
    return color;
}

float compute_depth(vec3 pos) {
    vec4 clip_space_pos = projection * view * vec4(pos.xyz, 1.0);
    return (clip_space_pos.z / clip_space_pos.w);
}

void main() {
    float t = -near_point.y / (far_point.y - near_point.y);
    vec3 fragPos3D = near_point + t * (far_point - near_point);
    gl_FragDepth = compute_depth(fragPos3D);
    color = grid(fragPos3D, 1) * float(t > 0);
}
