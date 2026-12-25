#version 450
// Fixed-function vertex shader (D3D9 transform, lighting, texcoord generation, vertex fog)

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

layout(location = 0) in vec4 v0;  // POSITION0
layout(location = 3) in vec4 v3;  // NORMAL0
layout(location = 5) in vec4 v5;  // COLOR0
layout(location = 7) in vec4 v7;  // TEXCOORD0

layout(location = 0) out vec4 out_T0;
layout(location = 1) out vec4 out_T1;
layout(location = 2) out vec4 out_T2;
layout(location = 3) out vec4 out_T3;
layout(location = 4) out vec4 out_T4;
layout(location = 5) out vec4 out_T5;
layout(location = 6) out vec4 out_T6;
layout(location = 7) out vec4 out_T7;
layout(location = 8) out vec4 out_C0;
layout(location = 9) out vec4 out_C1;
layout(location = 10) out float out_Fog;
out float gl_ClipDistance[6];
invariant gl_Position;

void d3d_clip(vec4 pos) {
    for (int i = 0; i < 6; i++)
        gl_ClipDistance[i] = ((rs.miscI.y >> i) & 1) != 0 ? dot(pos, rs.clipPlanes[i]) : 1.0;
}
// D3D9 vertex fog factor (D3DRS_FOGVERTEXMODE) for fog distance d.
float ff_vertex_fog(float d) {
    if (rs.fogModes.z == 3) return clamp((rs.fogParams.y - d) * rs.fogParams.w, 0.0, 1.0);
    float e = d * rs.fogParams.z;
    if (rs.fogModes.z == 2) e *= e;
    return exp(-e);
}
// D3D9 light i of the given D3DLIGHTTYPE (1 point, 2 spot, 3 directional); P, N in view space.
void ff_light(int i, int type, vec3 P, vec3 N, inout vec4 amb, inout vec4 dif, inout vec4 spec) {
    vec4 p = ff.lights[i].params, p2 = ff.lights[i].params2;
    vec3 L;
    float att = 1.0;
    if (type == 3) {
        L = normalize(-ff.lights[i].direction.xyz);
    } else {
        vec3 d = ff.lights[i].position.xyz - P;
        float dist = length(d);
        L = normalize(d);
        att = dist > p.x ? 0.0 : min(1.0 / (p.z + dist * (p.w + dist * p2.x)), 3.402823466e+38);
        if (type == 2) {
            float rho = dot(-L, ff.lights[i].direction.xyz);
            att *= rho > p2.y ? 1.0 : rho > p2.z ? pow(clamp((rho - p2.z) / (p2.y - p2.z), 0.0, 1.0), p.y) : 0.0;
        }
    }
    float NdotL = clamp(dot(N, L), 0.0, 1.0);
    vec3 H = normalize(L - normalize(P));
    float NdotH = clamp(dot(N, H), 0.0, 1.0);
    amb += ff.lights[i].ambient * att;
    dif += ff.lights[i].diffuse * (NdotL * att);
    if (NdotL > 0.0 && NdotH > 0.0)
        spec += ff.lights[i].specular * (pow(NdotH, ff.materialPower.x) * att);
}

void main() {
    vec4 vpos = ff.worldView * v0;  // view space
    gl_Position = ff.worldViewProj * v0;
    vec3 nrm = mat3(ff.normalMatrix) * v3.xyz;

    // lighting: 0 light(s), local viewer
    vec4 lAmb = vec4(0.0), lDif = vec4(0.0), lSpec = vec4(0.0);
    vec4 mDiffuse = v5;
    vec4 mAmbient = v5;
    vec4 mSpecular = ff.materialSpecular;
    vec4 mEmissive = ff.materialEmissive;
    vec4 c0 = mEmissive + mAmbient * (ff.globalAmbient + lAmb) + mDiffuse * lDif;
    out_C0 = clamp(vec4(c0.rgb, mDiffuse.a), 0.0, 1.0);
    out_C1 = clamp(mSpecular * lSpec, 0.0, 1.0);

    // stage 0: PASSTHRU TEXCOORD0 (2 components), COUNT2
    out_T0 = ff.textureTransforms[0] * vec4(v7.xy, 1.0, 0.0);
    out_T0.zw = vec2(0.0);
    out_T1 = vec4(0.0);
    out_T2 = vec4(0.0);
    out_T3 = vec4(0.0);
    out_T4 = vec4(0.0);
    out_T5 = vec4(0.0);
    out_T6 = vec4(0.0);
    out_T7 = vec4(0.0);

    float fog = 1.0;
    if (rs.fogModes.x != 0 && rs.fogModes.y == 0 && rs.fogModes.z != 0)
        fog = ff_vertex_fog(rs.fogModes.w != 0 ? length(vpos.xyz) : abs(vpos.z));
    out_Fog = fog;
    d3d_clip(gl_Position);
}
