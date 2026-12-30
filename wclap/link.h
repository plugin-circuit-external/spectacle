// The plugin's module sends these to the editor in the page: they share no memory
#pragma once

enum : unsigned char {
    kFrameFrequencies = 64, // float for each bin, the same for all channels
    kFrameMagnitudes,       // float for each bin of the first channel, then of the second
};
