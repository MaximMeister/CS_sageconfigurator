#ifndef CUTTING_H
#define CUTTING_H

#include <vector>

struct Part {
    int width;
    int height;
    int quantity;
};

struct Sheet {
    int width;
    int height;
};

struct PlacedPart {
    int x;
    int y;
    int width;
    int height;
    int sheetIndex;
};

std::vector<PlacedPart> calculateCut(const Sheet &sheet, const std::vector<Part> &parts, int &usedSheets);

#endif
