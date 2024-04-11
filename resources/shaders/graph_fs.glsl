#version 330 core

#define NUM_POINT_LIGHT 2

in vec2 fTexCoord;
in vec3 fNormal;
in vec3 fPosition;
out vec4 color;

struct Material {
    vec3 mAmbient;
    vec3 mDiffuse;
    vec3 mSpecular;
    float mShininess;
};

uniform bool blinn;
uniform float alpha;
uniform sampler2D fTexture;
uniform vec3 fViewPos;                              //视点位置
uniform vec3 fLightPos[NUM_POINT_LIGHT];            //光源位置
uniform Material material;                          //物体材质


float GetDiffuseStrength(vec3 lightDir, vec3 norm) {
    return max(dot(norm, lightDir), 0.0);
}

float GetSpecularStrength(vec3 lightDir, vec3 norm) {
    vec3 viewDir = normalize(fViewPos - fPosition);     //视角方向
    if (!blinn) {
        vec3 reflectDir = reflect(-lightDir, norm);         //反射光方向
        return pow(max(dot(viewDir, reflectDir), 0.0), material.mShininess);
    }
    else {
        vec3 halfDir = normalize(lightDir + viewDir);   //半程向量
        return pow(max(dot(halfDir, norm), 0.0), material.mShininess);
    }
}

vec3 GetLightPoint(vec3 lightPos, vec3 norm) {
    vec3 lightDir = normalize(lightPos - fPosition);
    float iDif = GetDiffuseStrength(lightDir, norm);
    float iSpec = GetSpecularStrength(lightDir, norm);
    return texture(fTexture, fTexCoord).rgb * (material.mAmbient + iDif * material.mDiffuse + iSpec * material.mSpecular);
}

void main() {
    vec3 norm = normalize(fNormal);
    vec3 light = vec3(0.0);
    for(int i = 0; i < NUM_POINT_LIGHT; ++i) {
        light += GetLightPoint(fLightPos[i], norm);
    }
    color = vec4(light, alpha);
}
