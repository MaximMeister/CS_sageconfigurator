#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QtCore>
#include <QtGui>
#include <vector>

#include "cutting.h"

class SheetView;

class MainWindow : public QWidget {
   public:
    explicit MainWindow(QWidget *parent = nullptr);

   private:
    QComboBox *sheetSelector;
    QTableWidget *partsTable;
    QPushButton *addRowButton;
    QPushButton *removeRowButton;
    QPushButton *calculateButton;
    SheetView *sheetView;
    QTextEdit *resultArea;

    void runCalculation();
    std::vector<Part> readPartsFromTable() const;
    void addEmptyRow();
};

#endif  // MAINWINDOW_H
