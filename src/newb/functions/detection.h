#ifndef DETECTION_H
#define DETECTION_H

#include "utils.h"

struct nl_environment {
  bool end;
  bool nether;
  bool underwater;
  float desert;
  float deepdark;
  float palegarden;
  float rainFactor;
  float dayFactor;
  vec3 sunDir;
  vec3 moonDir;
  vec3 fogCol;
};

bool detectEnd(vec3 FOG_COLOR) {
  return FOG_COLOR.r==FOG_COLOR.b && (FOG_COLOR.r-FOG_COLOR.g>0.24 || (FOG_COLOR.g==0.0 && FOG_COLOR.r>0.1));
}

bool detectNether(vec3 FOG_COLOR, vec2 FOG_CONTROL) {

  float expectedFogX = 0.029 + (0.09*FOG_CONTROL.y*FOG_CONTROL.y);

  bool netherFogCtrl = (FOG_CONTROL.x<0.14  && abs(FOG_CONTROL.x-expectedFogX) < 0.02);
  bool netherFogCol = (FOG_COLOR.r+FOG_COLOR.g)>0.0;

  bool underLava = FOG_CONTROL.x == 0.0 && FOG_COLOR.b == 0.0 && FOG_COLOR.g < 0.18 && FOG_COLOR.r-FOG_COLOR.g > 0.1;

  return (netherFogCtrl && netherFogCol) || underLava;
}

bool detectUnderwater(vec3 FOG_COLOR, vec2 FOG_CONTROL) {
  return FOG_CONTROL.x==0.0 && FOG_CONTROL.y<0.8 && (FOG_COLOR.b>FOG_COLOR.r || FOG_COLOR.g>FOG_COLOR.r);
}

float cc_dawn_factor(float d) {
  float w = mix(0.12, 0.2, step(0.0, d));
  float x = clamp(abs(d)/w, 0.0, 1.0);
  return 1.0 - x*x*(3.0 - 2.0*x);
}

float cc_detect_warped(vec3 fogCol) {
  float r = fogCol.r + 0.0001;
  float purple = smoothstep(0.55, 0.8, fogCol.b/r);
  float lowGreen = 1.0 - smoothstep(0.35, 0.6, fogCol.g/r);
  float lit = smoothstep(0.02, 0.05, fogCol.r);
  return purple*lowGreen*lit;
}

float cc_desert_window(vec2 FOG_CONTROL) {
  return smoothstep(0.76, 0.80, FOG_CONTROL.y)*(1.0 - smoothstep(0.90, 0.94, FOG_CONTROL.y));
}

float cc_detect_desert(vec3 FOG_COLOR, vec2 FOG_CONTROL) {
  float other = float(detectEnd(FOG_COLOR) || detectNether(FOG_COLOR, FOG_CONTROL) || detectUnderwater(FOG_COLOR, FOG_CONTROL));
  return cc_desert_window(FOG_CONTROL)*(1.0 - other);
}

float cc_deepdark_window(vec2 FOG_CONTROL) {
  return smoothstep(0.54, 0.57, FOG_CONTROL.y)*(1.0 - smoothstep(0.63, 0.66, FOG_CONTROL.y))*smoothstep(0.02, 0.05, FOG_CONTROL.x);
}

float cc_detect_deepdark(vec3 FOG_COLOR, vec2 FOG_CONTROL) {
  float other = float(detectEnd(FOG_COLOR) || detectNether(FOG_COLOR, FOG_CONTROL) || detectUnderwater(FOG_COLOR, FOG_CONTROL));
  return cc_deepdark_window(FOG_CONTROL)*(1.0 - other);
}

float cc_palegarden_window(vec2 FOG_CONTROL) {
  return smoothstep(0.39, 0.42, FOG_CONTROL.y)*(1.0 - smoothstep(0.48, 0.51, FOG_CONTROL.y))*smoothstep(0.02, 0.05, FOG_CONTROL.x);
}

float cc_detect_palegarden(vec3 FOG_COLOR, vec2 FOG_CONTROL) {
  float other = float(detectEnd(FOG_COLOR) || detectNether(FOG_COLOR, FOG_CONTROL) || detectUnderwater(FOG_COLOR, FOG_CONTROL));
  return cc_palegarden_window(FOG_CONTROL)*(1.0 - other);
}

float detectRain(vec3 FOG_CONTROL) {
  vec2 clear = vec2(0.5 + 20.0/FOG_CONTROL.z, 1.0);
  vec2 rain = vec2(0.23, 0.70);
  vec2 factor = clamp((FOG_CONTROL.xy-clear)/(rain-clear), vec2(0.0,0.0), vec2(1.0,1.0));
  float val = factor.x*factor.y;
  return val*val*(3.0 - 2.0*val);
}

float detectDayFactor(vec3 FOG_COLOR) {
  return min(dot(FOG_COLOR, vec3(0.5,0.7,0.5)), 1.0);
}

nl_environment calculateSunParams(nl_environment env, float TIME_OF_DAY) {
  float t = 2.0 * PI * TIME_OF_DAY;
  vec3 sunDir = vec3(sin(t), cos(t), 0.0);
  vec3 moonDir = vec3(-sunDir.x, -sunDir.y, 0.0);
  env.dayFactor = sunDir.y;

  sunDir.yz = mul(rmat2(-degToRad(NL_SUN_PATH_TILT)), sunDir.yz);
  sunDir.xz = mul(rmat2(degToRad(NL_SUN_PATH_YAW)), sunDir.xz);

  moonDir.yz = mul(rmat2(-degToRad(NL_MOON_PATH_TILT)), moonDir.yz);
  moonDir.xz = mul(rmat2(degToRad(NL_MOON_PATH_YAW)), moonDir.xz);

  env.sunDir = sunDir;
  env.moonDir = moonDir;

  return env;
}

nl_environment nlDetectEnvironment(float TIME_OF_DAY, vec3 FOG_COLOR, vec3 FOG_CONTROL) {
  nl_environment env;
  env.end = detectEnd(FOG_COLOR);
  env.nether = detectNether(FOG_COLOR, FOG_CONTROL.xy);
  env.underwater = detectUnderwater(FOG_COLOR, FOG_CONTROL.xy);
  env.rainFactor = detectRain(FOG_CONTROL.xyz);
  env.desert = cc_detect_desert(FOG_COLOR, FOG_CONTROL.xy);
  env.deepdark = cc_detect_deepdark(FOG_COLOR, FOG_CONTROL.xy);
  env.palegarden = cc_detect_palegarden(FOG_COLOR, FOG_CONTROL.xy);
  env.fogCol = FOG_COLOR;
  env = calculateSunParams(env, TIME_OF_DAY);
  return env;
}

#endif
