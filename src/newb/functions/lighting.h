#ifndef LIGHTING_H
#define LIGHTING_H

#include "detection.h"
#include "sky.h"
#include "utils.h"
#include "noise.h"
#include "clouds.h"

vec3 sunLightTint(float dayFactor, float rain) {
  float nightFactor = step(dayFactor, 0.0);
  float dawnFactor = cc_dawn_factor(dayFactor);
  vec3 tint = mix(NL_NOON_SUNLIGHT_COL, NL_NIGHT_MOONLIGHT_COL, nightFactor);
  tint = mix(tint, NL_DAWN_SUNLIGHT_COL, dawnFactor);
  tint = mix(tint, vec3_splat(dot(tint, vec3_splat(0.33))), rain);
  return tint;
}

vec3 nlLighting(
  sampler2D tex, nl_skycolor skycol, nl_environment env, vec3 wPos, out vec3 torchColor, vec3 COLOR,
  vec2 uv1, vec2 lit, bool isTree, float shade, highp float t, float renderdistance, float TIME_OF_DAY, vec3 CAMERA_POS
) {
  vec3 light;

  if (env.underwater) {
    torchColor = NL_UNDERWATER_TORCH_COL;
  } else if (env.end) {
    torchColor = NL_END_TORCH_COL;
  } else if (env.nether) {
    torchColor = NL_NETHER_TORCH_COL;
  } else {
    torchColor = NL_OVERWORLD_TORCH_COL;
  }
  torchColor = mix(torchColor, cc_deep_torch_col, env.deepdark);

  float torchAttenuation = (NL_TORCHLIGHT_INTENSITY*(1.0 + cc_deep_torch_gain*env.deepdark)*uv1.x)/(0.5-0.45*lit.x);

  #ifdef NL_BLINKING_TORCH
    torchAttenuation *= 1.0 - 0.19*noise1D(t*8.0);
  #endif

  vec3 torchLight = torchColor*torchAttenuation;
  float gameBrightness = texelFetch(tex, ivec2(0,0), 0).g;
  float lum = 0.0;

  if (env.nether || env.end) {

    light = env.end ? NL_END_AMBIENT : NL_NETHER_AMBIENT;
    light *= gameBrightness;

    lum = luminance(light);
    light += skycol.horizon/(1.0+lum);
    light *= mix(vec3_splat(1.0), cc_warped_tint, cc_detect_warped(env.fogCol)*float(env.nether));

  } else {
    float nightFactor = step(env.dayFactor, 0.0);
    float dawnFactor = cc_dawn_factor(env.dayFactor);
    float nightIntensity = 1.0-(0.5+0.5*env.dayFactor);
    nightIntensity *= nightIntensity;

    float sunLightAttenuation = clamp(0.5*(((2.0*step(TIME_OF_DAY, 0.5)-1.0)*(wPos.x*cos(NL_SUN_PATH_YAW)+wPos.y*sin(NL_SUN_PATH_YAW))/renderdistance) + 1.0), 0.0, 1.0);
    sunLightAttenuation = mix(1.0, sunLightAttenuation*sunLightAttenuation, dawnFactor);
    sunLightAttenuation *= 1.0-0.4*env.rainFactor;

    float shadow = smoothstep(cc_shadow_lo, cc_shadow_hi, uv1.y);
    shadow = max(shadow, (1.0 - NL_SHADOW_INTENSITY + (0.6*NL_SHADOW_INTENSITY*nightIntensity))*lit.y);
    shadow *= mix(cc_face_shade, 1.0, smoothstep(0.55, 0.95, shade));
    #if defined(NL_CLOUD_SHADOW) && (NL_CLOUD_TYPE == 1 || NL_CLOUD_TYPE == 2)
      vec3 mainLightDir = env.sunDir.y > 0.0 ? env.sunDir : env.moonDir;
      vec3 gPos = wPos + CAMERA_POS;
      float cloudRelativeHeight = gPos.y-187.0;
      vec2 projectionOffset = cloudRelativeHeight*mainLightDir.xz/mainLightDir.y;
      vec2 projectedPos = gPos.xz + projectionOffset;
      float cloudFade = 1.0 - smoothstep(0.5, 1.0, length(0.002*(wPos.xz + projectionOffset)));
      cloudFade *= (1.0-dawnFactor*dawnFactor)*clamp(-0.12*(cloudRelativeHeight-7.0), 0.0, 1.0);
      float cmask;
      #if NL_CLOUD_TYPE == 1
        cmask = cloudNoise2D(projectedPos*NL_CLOUD1_SCALE, t, env.rainFactor)*cloudFade;
      #elif NL_CLOUD_TYPE == 2
        projectedPos = NL_CLOUD2_SCALE * (projectedPos + vec2(1.0, 0.5) * (t * NL_CLOUD2_VELOCITY));
        cmask = cloudDf(vec3(projectedPos.x, 0.5, projectedPos.y), env.rainFactor, NL_CLOUD2_SHAPE)*cloudFade;
      #endif
      shadow *= 0.3 + 0.7*(1.0 - smoothstep(0.0, 0.6, cmask));
    #endif

    light = (NL_SUNLIGHT_INTENSITY*shadow*sunLightAttenuation)*sunLightTint(env.dayFactor, env.rainFactor);

    lum = luminance(light);
    float dayW = smoothstep(0.1, 0.5, env.dayFactor);
    vec3 ambient = skycol.horizon + skycol.zenith;
    ambient = mix(vec3_splat(luminance(ambient)), ambient, mix(1.0, cc_ambient_sat, dayW));
    light += ambient*(mix(1.0, cc_ambient_gain, dayW)*uv1.y/(1.0+lum));

    float inShadow = clamp(1.0 - shadow, 0.0, 1.0);
    light += cc_shadow_tint*(inShadow*uv1.y*(1.0 - 0.8*dawnFactor));
    light += cc_deep_ambient_col*(env.deepdark*gameBrightness);
    light *= 1.0 - cc_pale_dark*env.palegarden;

  }

  lum = luminance(light);
  light += torchLight/(1.0+lum);

  if (!(env.nether || env.end)) {
    lum = luminance(light);
    light += vec3_splat(gameBrightness*(NL_MIN_LIGHTING_BOOST*(1.0 - 0.7*env.deepdark)/(1.0+lum)));
  }

  light *= COLOR.g > 0.35 ? 1.0 : 0.8;

  if (isTree) {
    light *= 1.25;
  }

  return light;
}

void nlUnderwaterLighting(inout vec3 light, inout vec3 pos, vec2 lit, vec2 uv1, vec3 tiledCpos, vec3 cPos, highp float t, vec3 horizonCol) {
  if (uv1.y < 0.9) {
    float caustics = disp(tiledCpos, NL_WATER_WAVE_SPEED*t);
    caustics *= 3.0*caustics;
    light += NL_UNDERWATER_BRIGHTNESS + NL_CAUSTIC_INTENSITY*caustics*(0.15 + lit.y + lit.x*0.7);
  }
  light *= mix(normalize(horizonCol), vec3_splat(0.6), lit.y*0.6);
  #ifdef NL_UNDERWATER_WAVE
    pos.xy += NL_UNDERWATER_WAVE*min(0.05*pos.z,0.6)*sin(t*1.2 + dot(cPos,vec3_splat(PI_HALF)));
  #endif
}

vec3 nlEntityLighting(nl_skycolor skycol, nl_environment env, vec3 pos, vec4 normal, vec3 wPos, mat4 world, vec4 tileLightCol, vec4 overlayCol, vec3 horizonEdgeCol, float t, float TIME_OF_DAY, float renderdistance, vec3 CAMERA_POS) {
  float l = tileLightCol.b;
  float tl = tileLightCol.r;
  float lum;
  vec3 light;
  vec3 N = normalize(mul(world, normal)).xyz;
  vec3 V = normalize(-wPos);
  if (env.nether || env.end) {
    tl = max(tl-0.6, 0.0);
    tl *= 21.0*tl;

    light = env.end ? NL_END_AMBIENT : NL_NETHER_AMBIENT;
    light *= min(tileLightCol.b, 0.25);

    lum = luminance(light);
    light += skycol.horizon/(1.0+lum);
    light *= mix(vec3_splat(1.0), cc_warped_tint, cc_detect_warped(env.fogCol)*float(env.nether));
  } else {
    tl = max(tl-0.08, 0.0);
    tl *= 4.0*tl;

    float nightFactor = step(env.dayFactor, 0.0);
    float dawnFactor = cc_dawn_factor(env.dayFactor);
    float nightIntensity = 1.0-(0.5+0.5*env.dayFactor);
    nightIntensity *= nightIntensity;

    float sunLightAttenuation = clamp(0.5*(((2.0*step(TIME_OF_DAY, 0.5)-1.0)*(wPos.x*cos(NL_SUN_PATH_YAW)+wPos.y*sin(NL_SUN_PATH_YAW))/renderdistance) + 1.0), 0.0, 1.0);
    sunLightAttenuation = mix(1.0, sunLightAttenuation*sunLightAttenuation, dawnFactor);
    sunLightAttenuation *= 1.0-0.5*env.rainFactor;

    light = (NL_SUNLIGHT_INTENSITY*l*sunLightAttenuation)*sunLightTint(env.dayFactor, env.rainFactor);
    light *= 0.9 + max(N.y, 0.0);
    vec3 keyDir = mix(env.moonDir, env.sunDir, step(0.0, env.sunDir.y));
    light += sunLightTint(env.dayFactor, env.rainFactor)*(cc_entity_key*max(dot(N, keyDir), 0.0)*l);

    lum = luminance(light);
    light += (skycol.horizon + skycol.zenith)*(l/(1.0+lum));

    float keyFacing = smoothstep(-0.35, 0.35, dot(N, keyDir));
    light *= mix(1.0, mix(cc_entity_shade, 1.0, keyFacing), l*(1.0 - env.rainFactor));
    light *= 1.0 - cc_pale_dark*env.palegarden;
  }

  vec3 torchColor;
  if (env.underwater) {
    torchColor = NL_UNDERWATER_TORCH_COL;
  } else if (env.end) {
    torchColor = NL_END_TORCH_COL;
  } else if (env.nether) {
    torchColor = NL_NETHER_TORCH_COL;
  } else {
    torchColor = NL_OVERWORLD_TORCH_COL;
  }
  torchColor = mix(torchColor, cc_deep_torch_col, env.deepdark);

  lum = luminance(light);
  light += torchColor*((1.0 - smoothstep(0.0, 0.1, tileLightCol.b-tileLightCol.r))*NL_TORCHLIGHT_INTENSITY*(1.0 + cc_deep_torch_gain*env.deepdark)*tl/(1.0+lum));

  lum = luminance(light);
  if (!(env.nether || env.end)) {
    lum = luminance(light);
    light += vec3_splat(min(tileLightCol.r, 0.15)*(NL_MIN_LIGHTING_BOOST*(1.0 - 0.7*env.deepdark)/(1.0+lum)));
    light += cc_deep_ambient_col*(env.deepdark*0.15);
  }

  if (env.underwater) {
    vec3 gPos = wPos + CAMERA_POS;
    float caustics = 0.2 + 0.2*sin(dot(gPos, vec3(1.8, 2.4, 2.1)) + 0.8*t);
    light += 0.8*NL_UNDERWATER_BRIGHTNESS + NL_CAUSTIC_INTENSITY*caustics*(0.1 + tl);
    light *= mix(normalize(skycol.horizon), vec3_splat(0.5), tileLightCol.b*0.2);
  }

  vec3 rimCol = mix(mix(skycol.horizonEdge, cc_nether_rim_col, float(env.nether)), cc_end_rim_col, float(env.end));
  rimCol = mix(rimCol, cc_deep_torch_col, env.deepdark);
  float rim = pow(1.0 - max(dot(N, V), 0.0), 3.0);
  light += rimCol*(cc_entity_rim*rim*(0.4 + 0.6*l));
  light = max(mix(vec3_splat(luminance(light)), light, cc_entity_sat), vec3_splat(0.0))*cc_entity_gain;

  lum = luminance(light);
  light += vec3_splat(overlayCol.a*(1.5/(1.0+lum)));

  return light;
}

float nlEntityEdgeHighlight(vec4 edgemap) {
  #ifdef NL_ENTITY_EDGE_HIGHLIGHT
    vec2 len = min(abs(edgemap.xy),abs(edgemap.zw));
    len *= len;
    len *= len;
    float ambient = len.x + len.y*(1.0-len.x);
    return NL_ENTITY_BRIGHTNESS + ambient*NL_ENTITY_EDGE_HIGHLIGHT;
  #else
    return 1.0;
  #endif
}

vec4 nlEntityEdgeHighlightPreprocess(vec2 texcoord) {
  vec4 edgeMap = fract(vec4(texcoord*128.0, texcoord*256.0));
  return 2.0*step(edgeMap, vec4_splat(0.5)) - 1.0;
}

vec4 nlLavaNoise(vec3 gPos, float t) {
  float n = movingNoise2D(gPos.xz + gPos.yy, NL_LAVA_NOISE_SPEED*t, 0.9);
  n *= n;
  return vec4(cc_lava_gain*mix(vec3(0.9, 0.5, 0.05)*smoothstep(-0.1, 0.5, n), vec3_splat(1.6), n*n), n);
}

#ifdef cc_dir_shadow
vec3 cc_directional_shadow(vec3 n, vec2 uv1, nl_environment env) {
  float wSun = smoothstep(-0.12, 0.2, env.sunDir.y);
  float wMoon = cc_dir_moon*smoothstep(-0.12, 0.2, env.moonDir.y);
  float litSun = smoothstep(cc_dir_ndl_lo, cc_dir_ndl_hi, dot(n, env.sunDir));
  float litMoon = smoothstep(cc_dir_ndl_lo, cc_dir_ndl_hi, dot(n, env.moonDir));
  float skyMask = smoothstep(cc_dir_sky_lo, cc_dir_sky_hi, uv1.y);
  float amount = cc_dir_strength*skyMask*(1.0 - 0.7*env.rainFactor);
  float dark = amount*(wSun*(1.0 - litSun) + wMoon*(1.0 - litMoon));
  vec3 tint = mix(vec3_splat(1.0), cc_dir_tint, clamp(2.0*dark, 0.0, 1.0));
  return tint*(1.0 - dark);
}

float cc_contact_shadow(vec2 uv1) {
  float skyOpen = smoothstep(0.15, 0.6, uv1.y);
  float sky = pow(uv1.y, cc_dir_ao_pow);
  return 1.0 - cc_dir_ao*skyOpen*(1.0 - sky)*(1.0 - uv1.x);
}
#endif

#endif
