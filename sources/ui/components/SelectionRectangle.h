#pragma once
#include "NanoVG.hpp"
class ColorPalette;

class SelectionRectangle : public NanoSubWidget {
public:
    explicit SelectionRectangle(NanoTopLevelWidget *group, ColorPalette &palette);
    void onNanoDisplay() override;

private:
    ColorPalette &fPalette;
};
