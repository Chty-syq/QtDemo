#version 330 core

in vec3 near_point;
in vec3 far_point;
out vec4 color;

uniform mat4 view;
uniform mat4 projection;
uniform float zNear;
uniform float zFar;

vec4 compute_grid(vec3 fPos) {
    vec2 coord = fPos.xy;
    vec2 derivative = fwidth(coord);
    vec2 grid = abs(fract(coord - 0.5) - 0.5) / derivative;
    float line = min(grid.x, grid.y);
    float alpha0 = 1.0 - min(line, 1.0);

    float minimumz = min(derivative.y, 1);
    float minimumx = min(derivative.x, 1);

    coord = fPos.xy * 0.1;
    derivative = fwidth(coord);
    grid = abs(fract(coord - 0.5) - 0.5) / derivative;
    line = min(grid.x, grid.y);
    float alpha1 = 1.0 - min(line, 1.0);

    vec4 color = alpha1 > 0 ? vec4(vec3(0.6), alpha1) : vec4(vec3(0.4), alpha0);
    if(fPos.x > -minimumx && fPos.x < minimumx)  color.y = 1.0;
    if(fPos.y > -minimumz && fPos.y < minimumz)  color.x = 1.0;
    return color;
}

float compute_depth(vec3 fPos) {
    vec4 clip_space_pos = projection * view * vec4(fPos.xyz, 1.0);
    return (clip_space_pos.z / clip_space_pos.w);
}

float compute_fading(vec3 fPos) {
    float depth = compute_depth(fPos) * 2.0 - 1.0;  // put back [-1, 1]
    depth = max(min(depth, 1), -1);
    depth = (2.0 * zNear * zFar) / (zFar + zNear - depth * (zFar - zNear)); // get linear value between 0.01 and 100
    depth = depth / zFar; // normalize
    float fading = 1.0 - depth * depth;
    return fading;
}

void main() {
    float t = -near_point.z / (far_point.z - near_point.z);
    vec3 fPos = near_point + t * (far_point - near_point);
    gl_FragDepth = compute_depth(fPos);
    color = compute_grid(fPos) * float(t > 0);
    color.a *= compute_fading(fPos);
}
