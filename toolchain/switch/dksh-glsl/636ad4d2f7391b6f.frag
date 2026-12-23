#version 450
// Fixed-function pixel shader (D3D9 texture stage blending), 1 stage(s)

layout(binding = 2, std140) uniform D3DRenderState {
    vec4 fogColor;
    vec4 fogParams;
    ivec4 fogModes;
    vec4 alphaRef;
    ivec4 miscI;
    vec4 clipPlanes[6];
    vec4 bumpEnvMat[8];
    vec4 bumpEnvLum[8];
} rs;
struct FFLight {
    vec4 diffuse;
    vec4 specular;
    vec4 ambient;
    vec4 position;   // view space
    vec4 direction;  // view space, normalised, pointing from the light
    vec4 params;     // range, falloff, attenuation0, attenuation1
    vec4 params2;    // attenuation2, cos(theta / 2), cos(phi / 2), type
};
layout(binding = 3, std140) uniform FFState {
    mat4 worldView;
    mat4 normalMatrix;
    mat4 projection;
    mat4 worldViewProj;
    mat4 textureTransforms[8];
    vec4 materialDiffuse;
    vec4 materialAmbient;
    vec4 materialSpecular;
    vec4 materialEmissive;
    vec4 materialPower;
    vec4 globalAmbient;
    vec4 textureFactor;
    vec4 stageConstants[8];
    vec4 viewportInvScale;
    vec4 viewportInvOffset;
    FFLight lights[8];
} ff;

layout(binding = 0) uniform sampler2D s0;
layout(location = 0) in vec4 in_T0;
layout(location = 8) centroid in vec4 in_C0;
layout(location = 9) centroid in vec4 in_C1;
layout(location = 10) in float in_Fog;
layout(location = 0) out vec4 oC0;

const int d3d_alpha_on = 0;
vec4 d3d_fog(vec4 color, float vfog, float depth) {
    if (rs.fogModes.x == 0) return color;
    float f;
    int mode = rs.fogModes.y;
    if (mode == 0) f = vfog;
    else if (mode == 3) f = clamp((rs.fogParams.y - depth) * rs.fogParams.w, 0.0, 1.0);
    else { float d = depth * rs.fogParams.z; if (mode == 2) d *= d; f = exp(-d); }
    return vec4(mix(rs.fogColor.rgb, color.rgb, clamp(f, 0.0, 1.0)), color.a);
}
void d3d_alpha_test(float a) {
    if (d3d_alpha_on == 0) return;
    int func = rs.miscI.x;
    if (func == 8) return;
    float av = round(clamp(a, 0.0, 1.0) * 255.0), rv = round(rs.alphaRef.x * 255.0);
    bool pass;
    if (func == 1) pass = false;
    else if (func == 2) pass = av < rv;
    else if (func == 3) pass = av == rv;
    else if (func == 4) pass = av <= rv;
    else if (func == 5) pass = av > rv;
    else if (func == 6) pass = av != rv;
    else pass = av >= rv;
    if (!pass) discard;
}

void main() {
    vec4 tex0 = texture(s0, in_T0.xy);
    vec4 cur = in_C0, temp = vec4(0.0);
    // stage 0: color MODULATE(TEXTURE, CURRENT), alpha SELECTARG1(TEXTURE) -> CURRENT
    cur = vec4((tex0 * cur).rgb, tex0.a);
    oC0 = cur;
    oC0 = d3d_fog(oC0, in_Fog, gl_FragCoord.z / gl_FragCoord.w);
    d3d_alpha_test(oC0.a);
}
