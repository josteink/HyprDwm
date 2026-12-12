#pragma once

#include "../../helpers/Color.hpp"

namespace Motif {
    // OpenMotif XmeDrawShadows, raised: top and left are light, including the outer
    // top-right and bottom-left corners. The other two corners are 45-degree miters.
    bool raisedLight(float px, float py, float w, float h, float b);

    // Same 8-bit recipe as the CDE panel CSS: light is halfway to white, dark is half the face.
    CHyprColor shade(const CHyprColor& face, bool lightSide);

    // Blend a face toward white by amount (0 = face, 1 = white), preserving alpha.
    CHyprColor lighten(const CHyprColor& face, float amount);

    // Indigo Magic / 4DWM five-step ramp. 0 is the lightest, 5 the darkest,
    // 2 and 3 are the face itself.
    CHyprColor ramp(const CHyprColor& face, int step);
}
