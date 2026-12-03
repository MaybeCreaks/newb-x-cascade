$input v_color0, v_color1, v_fog, v_refl, v_texcoord0, v_lightmapUV, v_extra
#include <newb/config.h>
#ifdef cc_dir_shadow
  $input v_position
#endif

#include <bgfx_shader.sh>
#include <newb/main.sh>

uniform vec4 FogColor;
uniform vec4 FogAndDistanceControl;

#ifdef cc_dir_shadow
  uniform vec4 TimeOfDay;
#endif

SAMPLER2D_AUTOREG(s_MatTexture);
SAMPLER2D_AUTOREG(s_SeasonsTexture);
SAMPLER2D_AUTOREG(s_LightMapTexture);

void main() {
  #if defined(DEPTH_ONLY_OPAQUE) || defined(DEPTH_ONLY) || defined(INSTANCING)
    gl_FragColor = vec4(1.0,1.0,1.0,1.0);
    return;
  #endif

  #ifdef cc_dir_shadow
    highp vec3 dpx = dFdx(v_position)*1000.0;
    highp vec3 dpy = dFdy(v_position)*1000.0;
  #endif

  vec4 diffuse = texture2D(s_MatTexture, v_texcoord0);
  vec4 color = v_color0;

  #ifdef ALPHA_TEST
    if (diffuse.a < 0.6) {
      discard;
    }
  #endif

  #if defined(SEASONS) && (defined(OPAQUE) || defined(ALPHA_TEST))
    diffuse.rgb *= mix(vec3(1.0,1.0,1.0), texture2D(s_SeasonsTexture, v_color1.xy).rgb * 2.0, v_color1.z);
  #endif

  vec3 glow = nlGlow(s_MatTexture, v_texcoord0, v_extra.a);

  float pale = cc_detect_palegarden(FogColor.rgb, FogAndDistanceControl.xy);
  float blossom = smoothstep(0.5, 0.7, diffuse.r)*smoothstep(0.25, 0.45, diffuse.r - diffuse.b);
  glow += (pale*blossom*cc_eyeblossom_glow)*(diffuse.rgb*diffuse.rgb);

  diffuse.rgb *= diffuse.rgb;

  #if defined(TRANSPARENT) && !(defined(SEASONS) || defined(RENDER_AS_BILLBOARDS))
    if (v_extra.b > 0.9) {
      diffuse.rgb = vec3_splat(1.0 - NL_WATER_TEX_OPACITY*(1.0 - diffuse.b*1.8));
      diffuse.a = color.a;
    }
  #else
    diffuse.a = 1.0;
  #endif

  diffuse.rgb *= color.rgb;

  #if defined(cc_dir_shadow) && !defined(RENDER_AS_BILLBOARDS)
    if (v_extra.b < 0.9) {
      nl_environment env = nlDetectEnvironment(TimeOfDay.x, FogColor.rgb, FogAndDistanceControl.xyz);
      if (!(env.end || env.nether || env.underwater)) {
        highp vec3 dp = cross(dpx, dpy);
        vec3 n = dp/sqrt(max(dot(dp, dp), 0.0000001));
        n = mix(n, -n, step(0.0, dot(n, v_position)));
        diffuse.rgb *= cc_directional_shadow(n, v_lightmapUV, env)*cc_contact_shadow(v_lightmapUV);
      }
    }
  #endif
  diffuse.rgb += glow;

  if (v_extra.b > 0.9) {
    diffuse.rgb += v_refl.rgb*v_refl.a;
  } else if (v_refl.a > 0.0) {
    float dy = abs(dFdy(v_extra.g));
    if (dy < 0.0002) {
      float mask = v_refl.a*(clamp(v_extra.r*10.0,8.2,8.8)-7.8);
      diffuse.rgb *= 1.0 - 0.6*mask;
      diffuse.rgb += v_refl.rgb*mask;
    }
  }

  diffuse.rgb = mix(diffuse.rgb, v_fog.rgb, v_fog.a);

  diffuse.rgb = colorCorrection(diffuse.rgb);

  gl_FragColor = diffuse;
}
