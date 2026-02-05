#include "cutting.h"

std::vector<PlacedPart> calculateCut(

    const Sheet &sheet, const std::vector<Part> &parts, int &usedSheets

)

{
    std::vector<PlacedPart> result;
    usedSheets = 1;

    int currentX = 0;
    int currentY = 0;
    int rowHeight = 0;

    for (const Part &part : parts) {
        for (int i = 0; i < part.quantity; i = i + 1) {
            if (currentX + part.width > sheet.width) {
                currentX = 0;
                currentY = currentY + rowHeight;
                rowHeight = 0;
            }

            if (currentY + part.height > sheet.height) {
                usedSheets = usedSheets + 1;
                currentX = 0;
                currentY = 0;
                rowHeight = 0;
            }

            PlacedPart placed;
            placed.x = currentX;
            placed.y = currentY;
            placed.width = part.width;
            placed.height = part.height;
            placed.sheetIndex = usedSheets;

            result.push_back(placed);

            currentX = currentX + part.width;

            if (part.height > rowHeight) {
                rowHeight = part.height;
            }
        }
    }

    return result;
}
