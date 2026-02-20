#include "logicvisualizer.h"

void LogicVisualizer::setupHeaders(QTableWidget* table, int numVars){
    QStringList headers;
    headers << "Dec";
    for(int i = 0; i < numVars; ++i){
        headers << QString(QChar('A' + i));
    }
    headers << "Y";
    table->setHorizontalHeaderLabels(headers);

    table->horizontalHeader()->setStyleSheet(
        "QHeaderView::section {"
        "background-color: #087f5b;" // Màu xanh lá đậm
        "color: white;"              // Chữ trắng
        //"font-weight: bold;"
        "border: 1px solid #DCDCDC;"
        "}"
        );
}

void LogicVisualizer::fillInputs(QTableWidget* table, int row, int numVars){
    for(int col = 0; col < numVars; ++col){
        int bit = (row >> (numVars - 1 - col)) & 1;
        QTableWidgetItem* item = new QTableWidgetItem(QString::number(bit));
        item->setTextAlignment(Qt::AlignCenter);
        table->setItem(row, col + 1, item);
    }
}

void LogicVisualizer::fillOutputs(QTableWidget* table, int row, int numVars, const std::vector<int>& minterms, const std::vector<int>& dontCares){
    QString valF = "0";
    QColor colorF = Qt::black;

    if(std::find(minterms.begin(), minterms.end(), row) != minterms.end()){
        valF = "1";
        colorF = Qt::blue;
    }else if(std::find(dontCares.begin(), dontCares.end(), row) != dontCares.end()){
        valF = "X";
        colorF = Qt::gray;
    }

    QTableWidgetItem* item = new QTableWidgetItem(valF);
    item->setTextAlignment(Qt::AlignCenter);
    item->setForeground(colorF);
    item->setFont(QFont("Segoe UI", 10, QFont::Bold)); // Làm đậm Y
    table->setItem(row, numVars + 1, item);
}

void LogicVisualizer::drawTruthTable(QTableWidget* table, int numVars, const std::vector<int>& minterms, const std::vector<int>& dontCares){
    if(!table) return;

    int rows = std::pow(2, numVars);
    table->setRowCount(rows);
    table->setColumnCount(numVars + 2);

    setupHeaders(table, numVars);

    for(int i = 0; i < rows; ++i){
        QTableWidgetItem* decItem = new QTableWidgetItem(QString::number(i));
        decItem->setBackground(QColor(240, 240, 240));
        decItem->setTextAlignment(Qt::AlignCenter);
        decItem->setFont(QFont("Segoe UI", 9, QFont::DemiBold));
        table->setItem(i, 0, decItem);

        fillInputs(table, i, numVars);
        fillOutputs(table, i, numVars, minterms, dontCares);
    }

    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    // Ẩn tiêu đề dọc (cột số thứ tự 1, 2, 3...)
    table->verticalHeader()->setVisible(false);
}

void LogicVisualizer::setUpTruthTable(QTableWidget* table, int numVars){
    if(!table) return;
    int rows = std::pow(2, numVars);
    table->setRowCount(pow(2, numVars));
    table->setColumnCount(numVars + 2); // Dec + Biến + Y

    setupHeaders(table, numVars);

    for(int i = 0; i < rows; ++i){
        QTableWidgetItem* decItem = new QTableWidgetItem(QString::number(i));
        decItem->setBackground(QColor(240, 240, 240));
        decItem->setTextAlignment(Qt::AlignCenter);
        decItem->setFont(QFont("Segoe UI", 9, QFont::DemiBold));
        table->setItem(i, 0, decItem);

        fillInputs(table, i, numVars);

        QTableWidgetItem* yItem = new QTableWidgetItem("0");
        yItem->setTextAlignment(Qt::AlignCenter);
        yItem->setForeground(Qt::black);
        table->setItem(i, numVars + 1, yItem);
    }

    table->verticalHeader()->hide();
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers); // dùng sự kiện Click thay vì sửa Text
}

void LogicVisualizer::updateTableHeaders(QTableWidget* table, int numVars, int numOutputs){
    if(!table) return;
    int totalCol = 1 + numVars + numOutputs;
    table->setColumnCount(totalCol);

    QStringList headers;
    headers << "Dec";
    for(int i = 0; i < numVars; i++) headers << QString(QChar('A' + i));
    for(int i = 1; i <= numOutputs; i++) headers << QString("Y%1").arg(i);
    table->setHorizontalHeaderLabels(headers);

    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}

void LogicVisualizer::initializeOutputCells(QTableWidget* table, int numVars, int numOutputs){
    int rows = table->rowCount();
    for (int i = 0; i < rows; ++i) {
        for (int j = 1; j <= numOutputs; ++j) {
            int colIndex = numVars + j;
            if (!table->item(i, colIndex)) {
                QTableWidgetItem* item = new QTableWidgetItem("0");
                item->setTextAlignment(Qt::AlignCenter);
                table->setItem(i, colIndex, item);
            }
        }
    }
}
