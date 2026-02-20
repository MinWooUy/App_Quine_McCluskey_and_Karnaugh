#ifndef LOGICVISUALIZER_H
#define LOGICVISUALIZER_H

#include <QTableWidget>
#include <QHeaderView>
#include <vector>
#include <cmath>

class LogicVisualizer{
private:
    static void setupHeaders(QTableWidget* table, int numVars);
    static void fillInputs(QTableWidget* table, int row, int numVars);
    static void fillOutputs(QTableWidget* table, int row, int numVars, const std::vector<int>& minterms, const std::vector<int>& dontCares);
public:
    static void drawTruthTable(QTableWidget* table, int numVars, const std::vector<int>& minterms, const std::vector<int>& dontCares);
    static void setUpTruthTable(QTableWidget* table, int numVars);
    static void updateTableHeaders(QTableWidget* table, int numVars, int numOutputs);
    static void initializeOutputCells(QTableWidget* table, int numVars, int numOutputs);
};

#endif // LOGICVISUALIZER_H
