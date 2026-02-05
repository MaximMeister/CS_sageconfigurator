#ifndef SHEETVIEW_H
#define SHEETVIEW_H

#include <QtCore>
#include <QtGui>
#include <vector>

#include "cutting.h"

class SheetView : public QWidget {
   public:
    explicit SheetView(QWidget *parent = nullptr);

    void setSheet(const Sheet &sheet);
    void setPlacedParts(const std::vector<PlacedPart> &parts);

   protected:
    void paintEvent(QPaintEvent *event) override;

   private:
    Sheet m_sheet;
    std::vector<PlacedPart> m_parts;
};

#endif  // SHEETVIEW_H
