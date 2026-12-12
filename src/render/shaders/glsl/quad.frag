#version 300 es

#define ALLOW_INCLUDES
#extension GL_ARB_shading_language_include : enable
#include "defines.h"

precision highp float;
in vec4   v_color;
in vec2   v_texcoord;

uniform vec4  colorSRGB;
uniform vec4  color2;
uniform vec4  color2SRGB;
uniform int   gradientEnabled;
uniform float gradientAngle;

float gradientProgress() {
    float sine = sin(gradientAngle);
    return clamp(v_texcoord.y * sine + v_texcoord.x * (1.0 - sine), 0.0, 1.0);
}

#if USE_ROUNDING
uniform vec4  radius;
uniform float roundingPower;
uniform vec2  topLeft;
uniform vec2  fullSize;
#include "rounding.glsl"
#endif

layout(location = 0) out vec4 fragColor;
#if USE_MIRROR
layout(location = 1) out vec4 mirrorColor;
#endif
void main() {
    vec4  pixColor     = v_color;
    vec4  pixColorSRGB = colorSRGB;
    float progress     = 0.0;

    if (gradientEnabled != 0) {
        progress     = gradientProgress();
        pixColor     = mix(v_color, color2, progress);
        pixColorSRGB = mix(colorSRGB, color2SRGB, progress);
    }

#if USE_ROUNDING
    pixColor = rounding(pixColor, radius, roundingPower, topLeft, fullSize);
#endif

    fragColor = pixColor;
#if USE_MIRROR
#if USE_ROUNDING
    mirrorColor = rounding(pixColorSRGB, radius, roundingPower, topLeft, fullSize);
#else
    mirrorColor = pixColorSRGB;
#endif
#endif
}
