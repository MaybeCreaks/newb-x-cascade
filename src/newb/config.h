#ifndef nl_config_h
#define nl_config_h

#define NL_TONEMAP_TYPE 3
#define NL_GAMMA 1.33
#define NL_SATURATION 1.2
#define NL_TINT_LOW vec3(0.3,0.5,1.4)
#define NL_TINT_HIGH vec3(1.4,0.7,0.3)

#define NL_SUNLIGHT_INTENSITY 4.4
#define NL_TORCHLIGHT_INTENSITY 1.0
#define NL_SHADOW_INTENSITY 0.86
#define NL_MIN_LIGHTING_BOOST 1.8

#define NL_NETHER_AMBIENT vec3(3.2,1.5,1.3)
#define NL_END_AMBIENT vec3(2.0,1.3,2.8)

#define NL_DAWN_SUNLIGHT_COL vec3(1.0,0.48,0.3)
#define NL_NOON_SUNLIGHT_COL vec3(1.1,1.05,1.0)
#define NL_NIGHT_MOONLIGHT_COL vec3(0.01,0.03,0.2)

#define NL_OVERWORLD_TORCH_COL vec3(1.0,0.52,0.18)
#define NL_UNDERWATER_TORCH_COL vec3(1.0,0.52,0.18)
#define NL_NETHER_TORCH_COL vec3(1.0,0.52,0.18)
#define NL_END_TORCH_COL vec3(1.0,0.52,0.18)

#define NL_FOG 1.0
#define NL_MIST_DENSITY 0.18
#define NL_RAIN_MIST_OPACITY 0.12
#define NL_CLOUDY_FOG 0.1

#define NL_SKY_VOID_FACTOR 0.5
#define NL_SKY_VOID_DARKNESS 0.3
#define NL_SKY_RAIN_MIX_FACTOR 0.9

#define NL_DAWN_ZENITH_COL vec3(3.391,0.407,1.214)
#define NL_DAWN_HORIZON_COL vec3(3.971,0.802,0.550)
#define NL_DAWN_EDGE_COL vec3(3.971,2.073,0.731)
#define NL_DAY_ZENITH_COL vec3(0.052,3.391,5.956)
#define NL_DAY_HORIZON_COL vec3(0.156,3.265,4.567)
#define NL_DAY_EDGE_COL vec3(0.731,3.443,3.971)
#define NL_NIGHT_ZENITH_COL vec3(0.018,0.049,0.347)
#define NL_NIGHT_HORIZON_COL vec3(0.035,0.132,0.465)
#define NL_NIGHT_EDGE_COL vec3(0.064,0.215,0.853)
#define NL_RAIN_ZENITH_COL vec3(0.47,0.51,0.56)
#define NL_RAIN_HORIZON_COL vec3(0.6,0.6,0.6)

#define NL_END_ZENITH_COL vec3(0.005,0.003,0.024)
#define NL_END_HORIZON_COL vec3(0.050,0.019,0.132)

#define NL_RAINBOW
#define NL_RAINBOW_CLEAR 0.0
#define NL_RAINBOW_RAIN 0.4

#define NL_GLOW_TEX 3.2
#define NL_GLOW_SHIMMER 0.8
#define NL_GLOW_SHIMMER_SPEED 0.9

#define NL_PLANTS_WAVE 0.05
#define NL_LANTERN_WAVE 0.16
#define NL_WAVE_SPEED 2.8
#define NL_WAVE_RANGE 13.0

#define NL_WATER_TRANSPARENCY 0.9
#define NL_WATER_BUMP 0.0
#define NL_WATER_WAVE_SPEED 0.8
#define NL_WATER_TEX_OPACITY 0.3
#define NL_WATER_TINT vec3(0.1,4.0,4.6)

#define NL_UNDERWATER_BRIGHTNESS 0.8
#define NL_CAUSTIC_INTENSITY 1.9
#define NL_UNDERWATER_WAVE 0.1
#define NL_UNDERWATER_STREAKS 1.0
#define NL_UNDERWATER_TINT vec3(0.9,1.0,0.9)

#define NL_CLOUD_TYPE 0

#define NL_CLOUD0_THICKNESS 1.6
#define NL_CLOUD0_RAIN_THICKNESS 4.0
#define NL_CLOUD0_OPACITY 0.85

#define NL_CLOUD1_SCALE vec2(0.016, 0.022)
#define NL_CLOUD1_DEPTH 1.3
#define NL_CLOUD1_SPEED 0.04
#define NL_CLOUD1_DENSITY 0.54
#define NL_CLOUD1_OPACITY 0.9

#define NL_CLOUD2_THICKNESS 2.1
#define NL_CLOUD2_RAIN_THICKNESS 2.5
#define NL_CLOUD2_STEPS 5
#define NL_CLOUD2_SCALE vec2(0.033, 0.033)
#define NL_CLOUD2_SHAPE vec2(0.5, 0.4)
#define NL_CLOUD2_DENSITY 25.0
#define NL_CLOUD2_VELOCITY 0.8
#define NL_CLOUD2_LAYER2_OFFSET 143.0
#define NL_CLOUD2_LAYER2_THICKNESS 2.5
#define NL_CLOUD2_LAYER2_RAIN_THICKNESS 3.0
#define NL_CLOUD2_LAYER2_STEPS 3
#define NL_CLOUD2_LAYER2_SCALE vec2(0.03, 0.03)
#define NL_CLOUD2_LAYER2_SHAPE vec2(0.5, 0.4)
#define NL_CLOUD2_LAYER2_DENSITY 25.0
#define NL_CLOUD2_LAYER2_VELOCITY 0.8

#define NL_CLOUD3_SCALE vec2(0.03, 0.03)
#define NL_CLOUD3_SPEED 0.005
#define NL_CLOUD3_SHADOW 0.9
#define NL_CLOUD3_SHADOW_OFFSET 0.3

#define NL_AURORA 1.2
#define NL_AURORA_VELOCITY 0.03
#define NL_AURORA_SCALE 0.04
#define NL_AURORA_WIDTH 0.18
#define NL_AURORA_COL1 vec3(0.1,1.0,0.0)
#define NL_AURORA_COL2 vec3(0.1,0.0,1.0)

#define NL_CLOUD_AURORA_REFLECTION

#define NL_SHOOTING_STAR_PERIOD 6.0
#define NL_SHOOTING_STAR_DELAY 64.0

#define NL_GALAXY_VIBRANCE 0.7
#define NL_GALAXY_SPEED 0.03
#define NL_GALAXY_DAY_VISIBILITY 0.0

#define NL_CHUNK_LOAD_ANIM 100.0

#define NL_SUN_SIZE 1.0
#define NL_MOON_SIZE 1.0
#define NL_SUN_PATH_YAW 15.0
#define NL_MOON_PATH_YAW 17.0
#define NL_SUN_PATH_TILT 31.0
#define NL_MOON_PATH_TILT -28.0
#define NL_SUN_TILT 0.0
#define NL_MOON_TILT 0.0
#define cc_sunmoon_spin 0.5

#define NL_GROUND_RAIN_WETNESS 1.0
#define NL_GROUND_RAIN_PUDDLES 0.7

#define NL_ENTITY_BRIGHTNESS 0.65
#define NL_ENTITY_EDGE_HIGHLIGHT 0.41

#define NL_WEATHER_SPECK 0.6
#define NL_WEATHER_RAIN_SLANT 4.0
#define NL_WEATHER_PARTICLE_SIZE 1.0

#define NL_LAVA_NOISE
#define NL_LAVA_NOISE_SPEED 0.2

#define cc_dawn_belt_col vec3(1.5,0.35,0.75)
#define cc_dawn_glow_col vec3(1.8,0.9,0.35)
#define cc_day_glow_col vec3(0.7,1.1,1.3)
#define cc_night_glow_col vec3(0.04,0.09,0.28)
#define cc_dawn_fog 1.6
#define cc_dawn_spread 0.6
#define cc_shadow_lo 0.78
#define cc_shadow_hi 0.94
#define cc_face_shade 0.5
#define cc_shadow_tint vec3(0.06,0.06,0.14)
#define cc_nether_zenith_col vec3(0.25,0.08,0.4)
#define cc_nether_horizon_col vec3(1.1,0.2,0.35)
#define cc_nether_edge_col vec3(1.7,0.4,0.3)
#define cc_nether_fog_low vec3(0.434,0.067,0.187)
#define cc_nether_fog_high vec3(0.092,0.030,0.160)
#define cc_nether_fog_gain 1.0

#define cc_nether_biome_keep 0.15
#define cc_warped_fog_low vec3(0.113,0.731,0.515)
#define cc_warped_fog_high vec3(0.030,0.267,0.235)
#define cc_warped_zenith_col vec3(0.1,0.55,0.5)
#define cc_warped_horizon_col vec3(0.25,1.4,1.1)
#define cc_warped_edge_col vec3(0.4,1.9,1.5)
#define cc_warped_tint vec3(0.4,1.15,1.0)
#define cc_warped_fog 2.2
#define cc_warped_fog_min 0.3
#define cc_nether_rim_col vec3(1.6,0.6,0.25)
#define cc_end_glow_col vec3(0.15,0.04,0.3)
#define cc_end_wave_col vec3(1.0,0.25,1.9)
#define cc_end_fog 0.45
#define cc_end_stars 0.8
#define cc_ambient_sat 0.55
#define cc_ambient_gain 0.75
#define cc_glow_sat 1.5
#define cc_glow_gain 1.25
#define cc_water_fog 0.45
#define cc_lava_gain 1.8
#define cc_deep_zenith_col vec3(0.004,0.026,0.056)
#define cc_deep_horizon_col vec3(0.016,0.160,0.295)
#define cc_deep_edge_col vec3(0.037,0.625,1.152)
#define cc_deep_ambient_col vec3(0.2,1.0,1.5)
#define cc_deep_torch_col vec3(0.15,0.95,1.4)
#define cc_deep_torch_gain 0.5
#define cc_deep_fog 1.5
#define cc_pale_zenith_col vec3(0.014,0.008,0.005)
#define cc_pale_horizon_col vec3(0.103,0.050,0.024)
#define cc_pale_edge_col vec3(0.160,0.079,0.035)
#define cc_pale_dark 0.6
#define cc_pale_fog 3.5
#define cc_pale_fog_min 0.35
#define cc_eyeblossom_glow 2.2
#define cc_eye_gain 1.6
#define cc_end_rim_col vec3(1.4,0.5,1.8)
#define cc_desert_zenith_col vec3(1.815,0.908,0.626)
#define cc_desert_horizon_col vec3(3.351,2.327,1.085)
#define cc_desert_edge_col vec3(3.781,2.960,1.278)
#define cc_desert_fog 2.0
#define cc_entity_key 1.3
#define cc_entity_rim 1.3
#define cc_entity_sat 1.25
#define cc_entity_shade 0.6
#define cc_entity_gain 1.1
#define cc_cloud_lift 0.5
#define cc_cloud_under 0.55
#define cc_cloud_under_edge 0.35
#define cc_cloud_dawn_col vec3(1.5,1.0,0.35)

#ifdef EXTREME
  #undef NL_SHADOW_INTENSITY
  #define NL_SHADOW_INTENSITY 0.95
  #define NL_GODRAY 0.6
  #undef cc_dawn_fog
  #define cc_dawn_fog 2.4
  #undef cc_face_shade
  #define cc_face_shade 0.75
  #define cc_dir_shadow
  #define cc_dir_strength 0.62
  #define cc_dir_ndl_lo -0.4
  #define cc_dir_ndl_hi 0.05
  #define cc_dir_sky_lo 0.78
  #define cc_dir_sky_hi 0.94
  #define cc_dir_moon 0.5
  #define cc_dir_tint vec3(0.82,0.92,1.12)
  #define cc_dir_ao 0.3
  #define cc_dir_ao_pow 2.5
  #undef NL_MIST_DENSITY
  #define NL_MIST_DENSITY 0.26
  #undef NL_CLOUDY_FOG
  #define NL_CLOUDY_FOG 0.3
  #define NL_SHOOTING_STAR 1.0
  #define NL_CLOUD0_MULTILAYER
#endif

#ifdef LOW
  #define NO_WAVE
  #undef cc_face_shade
  #define cc_face_shade 0.7
  #undef cc_dawn_fog
  #define cc_dawn_fog 0.6
  #undef cc_shadow_tint
  #define cc_shadow_tint vec3(0.0,0.0,0.0)
  #undef NL_CHUNK_LOAD_ANIM
  #undef NL_GLOW_SHIMMER
  #undef NL_GLOW_TEX
  #define NL_GLOW_TEX 0.0
  #undef NL_SHADOW_INTENSITY
  #define NL_SHADOW_INTENSITY 0.45
  #undef NL_CLOUDY_FOG
  #undef NL_LAVA_NOISE
  #undef NL_WEATHER_SPECK
  #undef NL_UNDERWATER_STREAKS
  #undef NL_RAIN_MIST_OPACITY
  #undef NL_CLOUD_AURORA_REFLECTION
#endif

#ifdef NO_WAVE
  #undef NL_PLANTS_WAVE
  #undef NL_LANTERN_WAVE
  #undef NL_UNDERWATER_WAVE
  #undef NL_WATER_WAVE
  #undef NL_RAIN_MIST_OPACITY
#endif

#endif
