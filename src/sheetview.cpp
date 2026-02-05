#include "sheetview.h"

SheetView::SheetView(QWidget *parent) : QWidget(parent) {
    // default sheet so paintEvent has something
    m_sheet.width = 1500;
    m_sheet.height = 3000;
}

void SheetView::setSheet(const Sheet &sheet) {
    m_sheet = sheet;
    update();
}

void SheetView::setPlacedParts(const std::vector<PlacedPart> &parts) {
    m_parts = parts;
    update();
}

void SheetView::paintEvent(QPaintEvent * /*event*/) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);

    const int margin = 10;
    int availW = width() - 2 * margin;
    int availH = height() - 2 * margin;

    if (m_sheet.width <= 0 || m_sheet.height <= 0 || availW <= 0 || availH <= 0) {
        return;
    }

    double scaleX = double(availW) / double(m_sheet.width);
    double scaleY = double(availH) / double(m_sheet.height);
    double scale = qMin(scaleX, scaleY);

    int sheetW = int(m_sheet.width * scale);
    int sheetH = int(m_sheet.height * scale);

    // center the sheet in the available area
    int originX = margin + (availW - sheetW) / 2;
    int originY = margin + (availH - sheetH) / 2;

    // Draw sheet background
    painter.save();
    QColor sheetColor = QColor(240, 240, 240);
    painter.fillRect(originX, originY, sheetW, sheetH, sheetColor);
    painter.setPen(Qt::black);
    painter.drawRect(originX, originY, sheetW, sheetH);
    painter.restore();

    // Draw each placed part
    int idx = 1;
    for (const PlacedPart &p : m_parts) {
        int x = originX + int(p.x * scale);
        int y = originY + int(p.y * scale);
        int w = qMax(1, int(p.width * scale));  // ensure visible
        int h = qMax(1, int(p.height * scale));

        // alternating fill color
        QColor fill = (idx % 2 == 0) ? QColor(200, 220, 255) : QColor(200, 255, 200);
        painter.fillRect(x + 1, y + 1, w - 1, h - 1, fill);
        painter.setPen(Qt::darkBlue);
        painter.drawRect(x, y, w, h);

        // small label: index and size
        QString label = QString::number(idx) + ": " + QString::number(p.width) + "x" + QString::number(p.height);
        painter.setPen(Qt::black);
        painter.drawText(x + 4, y + 14, label);

        idx++;
    }
}
