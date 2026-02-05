#include <QtCore>
#include <QtGui>

#include "cutting.h"
#include "mainwindow.h"
#include "sheetview.h"

MainWindow::MainWindow(QWidget *parent) : QWidget(parent) {
    // --- Controls ---
    sheetSelector = new QComboBox(this);
    sheetSelector->addItem("1500 x 3000 mm");
    sheetSelector->addItem("1250 x 2500 mm");

    partsTable = new QTableWidget(this);
    partsTable->setColumnCount(3);
    QStringList headers = {"Breite (mm)", "Höhe (mm)", "Menge"};
    partsTable->setHorizontalHeaderLabels(headers);
    partsTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    addRowButton = new QPushButton("Zeile hinzufügen", this);
    removeRowButton = new QPushButton("Zeile löschen", this);
    calculateButton = new QPushButton("Berechnen", this);

    sheetView = new SheetView(this);
    sheetView->setMinimumSize(400, 400);

    resultArea = new QTextEdit(this);
    resultArea->setReadOnly(true);
    resultArea->setMaximumHeight(120);

    // add a default row to start with
    addEmptyRow();

    // --- Layout ---
    // left side: selector + table + row-buttons + calculate + result
    QVBoxLayout *leftLayout = new QVBoxLayout;
    leftLayout->addWidget(new QLabel("Plattengröße:"));
    leftLayout->addWidget(sheetSelector);
    leftLayout->addWidget(partsTable);

    QHBoxLayout *rowButtons = new QHBoxLayout;
    rowButtons->addWidget(addRowButton);
    rowButtons->addWidget(removeRowButton);
    leftLayout->addLayout(rowButtons);

    leftLayout->addWidget(calculateButton);
    leftLayout->addWidget(new QLabel("Ergebnis:"));
    leftLayout->addWidget(resultArea);

    // main layout: left + right(view)
    QHBoxLayout *mainLayout = new QHBoxLayout(this);
    QWidget *leftWidget = new QWidget(this);
    leftWidget->setLayout(leftLayout);
    leftWidget->setMinimumWidth(420);
    mainLayout->addWidget(leftWidget);
    mainLayout->addWidget(sheetView, 1);

    setLayout(mainLayout);
    setWindowTitle("Sägeschnitt-Konfigurator");
    resize(1000, 600);

    // --- connections ---
    QObject::connect(addRowButton, &QPushButton::clicked, this, [this](bool) { addEmptyRow(); });

    QObject::connect(removeRowButton, &QPushButton::clicked, this, [this](bool) {
        int r = partsTable->currentRow();
        if (r >= 0) partsTable->removeRow(r);
    });

    // When changing sheet size, update view (no placed parts yet)
    QObject::connect(sheetSelector, &QComboBox::currentTextChanged, this, [this](const QString &) {
        // set sheet for view (so the frame updates)
        Sheet s;
        if (sheetSelector->currentText() == "1500 x 3000 mm") {
            s.width = 1500;
            s.height = 3000;
        } else {
            s.width = 1250;
            s.height = 2500;
        }
        sheetView->setSheet(s);
    });

    // Calculate button: runs algorithm and fills view + result
    QObject::connect(calculateButton, &QPushButton::clicked, this, [this](bool) { runCalculation(); });
}

void MainWindow::addEmptyRow() {
    int r = partsTable->rowCount();
    partsTable->insertRow(r);
    partsTable->setItem(r, 0, new QTableWidgetItem(QString::number(500)));
    partsTable->setItem(r, 1, new QTableWidgetItem(QString::number(300)));
    partsTable->setItem(r, 2, new QTableWidgetItem(QString::number(1)));
}

std::vector<Part> MainWindow::readPartsFromTable() const {
    std::vector<Part> parts;
    int rows = partsTable->rowCount();
    for (int r = 0; r < rows; ++r) {
        QTableWidgetItem *wItem = partsTable->item(r, 0);
        QTableWidgetItem *hItem = partsTable->item(r, 1);
        QTableWidgetItem *qItem = partsTable->item(r, 2);

        if (!wItem || !hItem || !qItem) continue;

        bool okW = false, okH = false, okQ = false;
        int w = wItem->text().toInt(&okW);
        int h = hItem->text().toInt(&okH);
        int q = qItem->text().toInt(&okQ);

        if (!okW || !okH || !okQ) continue;
        if (w <= 0 || h <= 0 || q <= 0) continue;

        parts.push_back(Part{w, h, q});
    }
    return parts;
}

void MainWindow::runCalculation() {
    // read sheet
    Sheet sheet;
    if (sheetSelector->currentText() == "1500 x 3000 mm") {
        sheet.width = 1500;
        sheet.height = 3000;
    } else {
        sheet.width = 1250;
        sheet.height = 2500;
    }

    // read parts
    std::vector<Part> parts = readPartsFromTable();
    if (parts.empty()) {
        resultArea->setPlainText("Keine gültigen Teile in der Tabelle.");
        sheetView->setPlacedParts({});
        return;
    }

    // compute
    int usedSheets = 0;
    std::vector<PlacedPart> placed = calculateCut(sheet, parts, usedSheets);

    // update view & result text
    sheetView->setSheet(sheet);
    sheetView->setPlacedParts(placed);

    // result text
    resultArea->clear();
    resultArea->append(QString("Benutzte Platten: ") + QString::number(usedSheets));
    resultArea->append(QString("Anzahl zugeschnittener Teile: ") + QString::number((int)placed.size()));
}
