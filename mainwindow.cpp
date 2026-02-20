#include "mainwindow.h"
#include <QMessageBox>
#include <QTableWidget>
#include "./ui_mainwindow.h"
#include "Quine_McCluskey.h"
#include "logicvisualizer.h"
#include <vector>
#include <string>
#include <sstream>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->txtResult->setReadOnly(true);
    ui->txtResultK->setReadOnly(true);
    ui->txtResult->setLineWrapMode(QTextEdit::NoWrap);
    ui->txtResultK->setLineWrapMode(QTextEdit::NoWrap);
    ui->stackedWidget->setCurrentIndex(0);
    ui->btnGoQMC->hide();                       // Ẩn
    ui->btnGoKarnaugh->hide();                  // Ẩn
    ui->titleLabelWel->hide();

    fullText =  "> Initializing System...\n"
                "> Loading QMC visual...[OK]\n"
                "> Loading K-map visual...[OK]\n"
                "> Welcome to QMC-K App!\n"
                "> Copyright by BUI GIA HUY _ 23207064 _ CLC1\n"
                "> System Ready! Please select a method:";

    currentPos = 0;
    typeTimer = new QTimer(this);
    connect(typeTimer, &QTimer::timeout, this, &MainWindow::updateTypewriter);

    // Tốc độ chạy chữ (50 ms)
    typeTimer->start(20);

    // Chỉ cho phép nhập số, dấu cách và chữ d/D
    QRegularExpression rx("^[0-9dD\\s]*$");
    QRegularExpressionValidator *validator = new QRegularExpressionValidator(rx, this);
    ui->txtInput->setValidator(validator);

    // Khởi tạo ở Page: Karnaugh
    ui->cbNumVars->setCurrentIndex(3); // 4 biến
    drawKMap(4);                       // Vẽ 4x4
}

void MainWindow::updateTypewriter(){
    if(currentPos < fullText.length()){
        QString currentDisplay = fullText.left(currentPos + 1);
        ui->lblTerminal->setText(currentDisplay);
        currentPos++;
    }else{
        typeTimer->stop(); // Chạy xong dừng

        ui->titleLabelWel->show();
        ui->btnGoQMC->show();
        ui->btnGoKarnaugh->show();

        //Hiệu ứng nháy con trỏ
        ui->lblTerminal->setText(fullText + " _");
    }
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_btnGoQMC_clicked(){
    // Chuyển StackedWidget sang trang index 1 (Trang QMC)
    ui->stackedWidget->setCurrentIndex(1);
    ui->statusbar->showMessage("Switched to Quine-McCluskey Engine.", 3000); // Thông báo
}

void MainWindow::on_btnGoKmap_clicked()
{
    ui->stackedWidget->setCurrentIndex(2);
}

void MainWindow::on_btnGoQMC_2_clicked()
{
    ui->stackedWidget->setCurrentIndex(1);
}

void MainWindow::on_btnGoKarnaugh_clicked(){
    ui->stackedWidget->setCurrentIndex(2);
    ui->statusbar->showMessage("Switched to K-map Engine.", 3000); // Thông báo
}

void MainWindow::on_btnBackToMenu_2_clicked(){
    ui->stackedWidget->setCurrentIndex(0);
}

void MainWindow::on_btnBackToMenu_clicked(){
    ui->stackedWidget->setCurrentIndex(0);
    // // Reset lại hiệu ứng Typewriter
    // currentPos = 0;
    // ui->lblTerminal->clear();
    // ui->btnGoQMC->hide();
    // ui->btnGoKarnaugh->hide();
    // typeTimer->start(50);
}

void MainWindow::on_btnSolve_clicked(){
    // qDebug() << "Nút nhấn đã được kích hoạt!";
    int v = ui->spinVars->value();
    int limit = static_cast<int>(pow(2, v));
    bool checkFlag = false;

    QString input = ui->txtInput->text().trimmed();
    std::string line = ui->txtInput->text().toStdString();
    std::vector<int> mList, dList;
    std::stringstream ss(line);
    std::string token;
    bool isDontCare = false;
    bool isPOS = ui->radioPOS ->isChecked();
    if(v == 0) {
        QMessageBox::information(this, "Thông báo", "Số lượng biến phải lớn hơn 0!");
        return;
    }
    while(ss >> token){
        if(token == "d" || token == "D"){
            isDontCare = true;
            continue;
        }

        try {
            int num = std::stoi(token);
            if(num < 0 || num >= limit){
                QMessageBox::critical(this, "Lỗi nhập liệu", QString("Giá trị %1 không hợp lệ! Với %2 biến, chỉ có thể nhập từ 0 đến #3.").arg(num).arg(v).arg(limit-1));
                ui->txtInput->clear();
                checkFlag = true;
                break;
            }

            if(!isDontCare) mList.push_back(num);
            else dList.push_back(num);
            // qDebug() << "Da them so:" << num << (isDontCare ? "(DC)" : "");
        } catch(const std::invalid_argument& e) {
            // qDebug() << "Ky tu khong hop le:" << QString::fromStdString(token);
            if(token != "d" && token != "D"){
                QMessageBox::warning(this, "Định dạng sai", "Ký tự '" + QString::fromStdString(token) + "'Chỉ có thể dùng chữ 'd'.");
            }
        }
    }

    if(!checkFlag){
        LogicVisualizer::drawTruthTable(ui->truthTable, v, mList, dList);

        if(!isPOS){ // SOP
            Quine_McCluskey solver(v, mList, dList);
            solver.searchPrimeImplicants();
            solver.selectEssentialPrimeImplicants();

            if(solver.displayExpression(isPOS) != "0"){
                QMessageBox::information(this, "Hoàn tất", "Đã tối ưu hóa biểu thức thành công!");
                ui->txtResult->setPlainText("Y = " + QString::fromStdString(solver.displayExpression(isPOS)));
            }else{
                ui->txtResult->setPlainText("Lỗi: Hãy nhập đầu vào");
            }
        }else{ // POS
            std::vector<int> maxTerm; // Danh sách tích cực đại
            for(int i = 0; i < limit; i++){
                if(std::find(mList.begin(), mList.end(), i) == mList.end() && std::find(dList.begin(), dList.end(), i) == dList.end()) maxTerm.push_back(i);
            }
            Quine_McCluskey solver(v, maxTerm, dList);
            solver.searchPrimeImplicants();
            solver.selectEssentialPrimeImplicants();

            if(solver.displayExpression(isPOS) != "1"){
                QMessageBox::information(this, "Hoàn tất", "Đã tối ưu hóa biểu thức thành công!");
                ui->txtResult->setPlainText("Y = " + QString::fromStdString(solver.displayExpression(isPOS)));
            }else{
                ui->txtResult->setPlainText("Lỗi: Hãy nhập đầu vào");
            }
        }
    }

    //qDebug() << isPOS;
}

int MainWindow::getMintermFromCoords(int c, int r, int numVars){
    int gray[] = {0, 1, 3, 2};

    if(numVars == 4) return (gray[c] << 2 | gray[r]);
    else if(numVars == 3) return (gray[c] << 1 | r);
    else if(numVars == 2) return (c << 1 | r);
    else if(numVars == 1) return r;

    return 0;
}

QPair <int, int> MainWindow::getCoordsFromMinterm(int minterm, int numVars){
    int invGray[] = {0, 1, 3, 2};

    if (numVars == 4) {
        int colVal = (minterm >> 2) & 0x03; // Lấy 2 bit cao
        int rowVal = minterm & 0x03;        // Lấy 2 bit thấp
        return qMakePair(invGray[rowVal], invGray[colVal]);
    }
    else if (numVars == 3) {
        int colVal = (minterm >> 2) & 0x01; // 1 bit cao cho cột (0 hoặc 1)
        int rowVal = minterm & 0x03;        // 2 bit thấp cho hàng
        return qMakePair(invGray[rowVal], colVal);
    }
    else if (numVars == 2) {
        return qMakePair(minterm & 0x01, (minterm >> 1) & 0x01);
    }
    return qMakePair(0, minterm); // 1 biến
}

void MainWindow::syncTableWindow(int minterm, QString Val, int outIdx){
    int numVars = ui->cbNumVars->currentIndex() + 1;
    QPair<int, int> pos = getCoordsFromMinterm(minterm, numVars);
    int r = pos.first;
    int c = pos.second;

    // Layout chính chứa các GroupBox
    QBoxLayout *mainLayout = qobject_cast<QBoxLayout*>(ui->containerKmap->layout());
    if(!mainLayout || outIdx > mainLayout->count()) return;

    // Truy cập GroupBox đầu ra thứ outIdx
    QLayoutItem *groupItem = mainLayout->itemAt(outIdx - 1);
    if(groupItem && groupItem->widget()){
        QGroupBox *group = qobject_cast<QGroupBox*> (groupItem->widget());

        QGridLayout *gridLayout = qobject_cast<QGridLayout*>(group->layout());
        if(gridLayout){
            QLayoutItem *cellItem = gridLayout->itemAtPosition(r + 1, c + 1);
            if(cellItem && cellItem->widget()){
                QPushButton *btn = qobject_cast<QPushButton*> (cellItem -> widget());
                if(btn){
                    btn->setText(Val);
                    if(Val == "1") btn->setStyleSheet("background-color: #e6fcf5; color: #f03e3e; border: 0.5px solid #dcdcdc; font-weight: bold;");
                    else if(Val == "X") btn->setStyleSheet("background-color: #e9ecef; color: #1098ad; border: 0.5px solid #dcdcdc; font-weight: bold;");
                    else if(Val == "0") btn->setStyleSheet("background-color: white; color: #343a40; border: 0.5px solid #dcdcdc;");
                }
            }
        }
    }
}

void MainWindow::clearKMap(){
    if(ui->containerKmap->layout()){
    //     ui->containerKmap->setLayout(new QGridLayout);
    // }
        QLayoutItem *child;
        while ((child = ui->containerKmap->layout()->takeAt(0)) != nullptr){
            if(child->widget()) {
                child->widget()->deleteLater();
            }
            delete child;
        }
    }
}

void MainWindow::setupSingleKMapGrid(QGridLayout *layout, int numVars, int outputIdx){
    int rows = (numVars == 4) ? 4 : 2;
    if(numVars == 1) rows = 1;
    int cols = (numVars >= 3) ? 4 : 2;

    layout->setSpacing(0);
    layout->setContentsMargins(5, 5, 5, 5);

    //layout->setRowStretch(0, 0);
    for(int i = 1; i <= rows; i++) layout->setRowStretch(i, 0);
    //layout->setColumnStretch(0, 0);
    for(int i = 1; i <= cols; i++) layout->setColumnStretch(i, 0);
    // layout->setVerticalSpacing(2);
    //layout->setHorizontalSpacing(2);

    QString context = "";
    if(numVars == 4) context = "CD \\ AB";
    else if(numVars == 3) context = "C \\ AB";
    else if(numVars == 2) context = "B \\ A";
    else if(numVars == 1) context = "Y" + QString::number(outputIdx + 1);
    QLabel *cornerLbl = new QLabel(context);
    cornerLbl->setAlignment(Qt::AlignCenter);
    cornerLbl->setStyleSheet("font-weight: bold; color: #087f5b; font-size: 10px; "
                             "background-color: #f8f9fa; padding: 2px; "
                             "border-bottom: 1px solid #dee2e6; border-right: 1px solid #dee2e6;");
    layout->addWidget(cornerLbl, 0, 0);

    QStringList rowGray = (rows == 4) ? QStringList{"00", "01", "11", "10"} : QStringList{"0", "1"};
    QStringList colGray = (cols == 4) ? QStringList{"00", "01", "11", "10"} : QStringList{"0", "1"};

        // Vẽ nhãn cột
    for(int c = 0; c < cols; c++){
        QLabel *lbl = new QLabel(colGray[c]);
        lbl->setAlignment(Qt::AlignCenter);
        lbl->setStyleSheet("font-weight: bold; color: #087f5b; border-bottom: 1px solid #dee2e6;");
        layout->addWidget(lbl, 0, c + 1);
    }

    // Vẽ nhãn hàng & các ô dữ liệu
    for(int r = 0; r < rows; r++){
        QLabel *lbl = new QLabel(rowGray[r]);
        lbl->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
        lbl->setStyleSheet("padding-right: 5px; font-weight: bold; color: #087f5b; border-right: 1px solid #dee2e6;");
        layout->addWidget(lbl, r + 1, 0);

        for(int c = 0; c < cols; c++){
            int minTerm = getMintermFromCoords(c, r, numVars);
            int colInTable = numVars + outputIdx;

            QString currentVal = "0";
            if(ui->truthTableKmap->item(minTerm, colInTable)){
                currentVal = ui->truthTableKmap->item(minTerm, colInTable)->text();
            }

            QPushButton *btn = new QPushButton(currentVal);
            btn->setFixedSize(45, 45);
            btn->setStyleSheet(
                "QPushButton {"
                "background-color: white; "
                "border: 1px solid #dcdcdc;"
                "color: #343a40;"
                "}"
                "QPushButton:hover{background-color: #f0f0f0;}"
                );

            if(currentVal == "1") {
                btn->setStyleSheet("background-color: #e6fcf5; color: #f03e3e; border: 0.5px solid #dcdcdc; font-weight: bold;");
            } else if(currentVal == "X") {
                btn->setStyleSheet("background-color: #e9ecef; color: #1098ad; border: 0.5px solid #dcdcdc; font-weight: bold;");
            } else {
                // Trạng thái "0" mặc định
                btn->setStyleSheet("background-color: white; color: #343a40; border: 0.5px solid #dcdcdc;");
            }

            // Lưu thông tin địa chỉ của button
            //int minTerm = getMintermFromCoords(c, r, numVars);
            btn->setProperty("minterm", minTerm);
            btn->setProperty("outIdx", outputIdx);

            // Kết nối sự kiện click để đổi 0 -> 1 -> X
            connect(btn, &QPushButton::clicked, [this, btn, numVars](){
                if(btn->text() == "0") {
                    btn->setText("1");
                    btn->setStyleSheet("background-color: #e6fcf5; color: #f03e3e; border: 0.5px solid #dcdcdc; font-weight: bold;");
                }else if(btn->text() == "1") {
                    btn->setText("X");
                    btn->setStyleSheet("background-color: #e9ecef; color: #1098ad; border: 0.5px solid #dcdcdc; font-weight: bold;");
                }
                else{
                    btn->setText("0");
                    btn->setStyleSheet("background-color: white; color: #343a40; border: 0.5px solid #dcdcdc;");
                }

                int m = btn->property("minterm").toInt();
                int yIdx = btn->property("outIdx").toInt();
                int colInTable = numVars + yIdx;
                ui->truthTableKmap->item(m, colInTable)->setText(btn->text());
            });

            layout->addWidget(btn, r + 1, c + 1);
        }
    }
}

void MainWindow::drawKMap(int numVars){
    clearKMap();
    QLayout *existingLayout = ui->containerKmap->layout();
    QVBoxLayout *mainLayout = qobject_cast<QVBoxLayout*>(existingLayout);

    if(!mainLayout){
        if(existingLayout) delete existingLayout;
        mainLayout = new QVBoxLayout(ui -> containerKmap);
        ui->containerKmap->setLayout(mainLayout);
    }
    mainLayout->setAlignment(Qt::AlignTop | Qt::AlignCenter);
    mainLayout->setSpacing(30); // Khoảng cách giữa các GroupBox
    mainLayout->setContentsMargins(20, 20, 20, 20);

    int numOutputs = ui->spinVars_2->value();

    for(int i = 1; i <= numOutputs; ++i){
        QGroupBox *group = new QGroupBox(QString("Karnaugh Map - Output Y%1").arg(i));
        group->setMinimumWidth(300);
        group->setStyleSheet("QGroupBox{color: #087f5b; border: 1px solid #dcdcdc; margin-top: 15px; padding: 20 20px;}");

        QGridLayout *gridLayout = new QGridLayout(group);
        gridLayout->setSpacing(0);
        gridLayout->setContentsMargins(15,15,15,15);
        gridLayout->setAlignment(Qt::AlignCenter);
        setupSingleKMapGrid(gridLayout, numVars, i);
        mainLayout->addWidget(group);
    }

    mainLayout->addStretch(1);
}

void MainWindow::on_truthTableKmap_cellClicked(int row, int column)
{
    int numVars = ui->cbNumVars->currentIndex() + 1;
    //int currentYIndex = ui->spinVars_2->value();

    if(column > numVars){ // click vào cột i
        QTableWidgetItem *item = ui->truthTableKmap->item(row, column);
        QString currentVal = item->text();
        QString nextVal = (currentVal == "0") ? "1" : (currentVal == "1") ? "X" : "0";
        item->setText(nextVal);

        int outIdx = column - numVars;
        if(nextVal == "1") item->setForeground(Qt::blue);
        else if(nextVal == "X") item->setForeground(Qt::gray);
        else item->setForeground(Qt::black);

        syncTableWindow(row, nextVal, outIdx);
    }
}

void MainWindow::refreshKMapDisplay(){
    int numVars = ui->cbNumVars->currentIndex() + 1;
    int currentYIndex = ui->spinVars_2->value();
    int yColumnInTable = numVars + currentYIndex;
    int totalMinterms = std::pow(2, numVars);

    for(int minterm = 0; minterm < totalMinterms; minterm++){
        QTableWidgetItem* item = ui->truthTableKmap->item(minterm, yColumnInTable);
        if(item){
            QString value = item->text();
            syncTableWindow(minterm, value, currentYIndex);
        }
    }
}

void MainWindow::on_cbNumVars_currentIndexChanged(int index)
{
    int numVars = index + 1;    // 0 -> 1 biến, 1 -> 2 biến
    int val = ui->spinVars_2->value();
    drawKMap(numVars);          // Gọi hàm vẽ lưới
    LogicVisualizer::setUpTruthTable(ui->truthTableKmap, numVars);
    if(val > 0){
        LogicVisualizer::updateTableHeaders(ui->truthTableKmap, numVars, val);
        LogicVisualizer::initializeOutputCells(ui->truthTableKmap, numVars, val);
        refreshKMapDisplay();
    }
}


void MainWindow::on_btnSolve_2_clicked()
{
    int v = ui->cbNumVars->currentIndex() + 1;
    int numOutputs = ui->spinVars_2->value();
    int limit = std::pow(2, v);
    QString outputHeader = "";

    QString finalResult;
    finalResult.append(outputHeader);

    for(int i = 1; i <= numOutputs; ++i){
        std::vector<int> mList, dList;
        int colY = v + i;

        for(int row = 0; row < limit; ++row){
            QString val = ui->truthTableKmap->item(row, colY)->text();
            if(val == "1") mList.push_back(row);
            else if(val == "X") dList.push_back(row);
        }

        Quine_McCluskey solver(v, mList, dList);
        solver.searchPrimeImplicants();
        solver.selectEssentialPrimeImplicants();

        bool isPos = ui->radioPOS_2->isChecked();
        if(!isPos){
            QString Expr = QString::fromStdString(solver.displayExpression(isPos));
            finalResult += QString("Y%1 = %2\n").arg(i).arg(Expr);
            finalResult += QString("\n");
        }else{
            std::vector<int> maxTerm; // Danh sách tích cực đại
            for(int i = 0; i < limit; i++){
                if(std::find(mList.begin(), mList.end(), i) == mList.end() && std::find(dList.begin(), dList.end(), i) == dList.end()) maxTerm.push_back(i);
            }
            Quine_McCluskey solver(v, maxTerm, dList);
            solver.searchPrimeImplicants();
            solver.selectEssentialPrimeImplicants();

            QString Expr = QString::fromStdString(solver.displayExpression(isPos));
            finalResult += QString("Y%1 = %2\n").arg(i).arg(Expr);
            finalResult += QString("\n");
        }
    }
    ui->txtResultK->setPlainText(finalResult);
}

void MainWindow::on_spinVars_2_valueChanged(int val)
{
    int numVars = ui->cbNumVars->currentIndex() + 1;
    drawKMap(numVars);
    LogicVisualizer::updateTableHeaders(ui->truthTableKmap, numVars, val);
    LogicVisualizer::initializeOutputCells(ui->truthTableKmap, numVars, val);
    refreshKMapDisplay();
}

void MainWindow::on_btnClear_clicked()
{
    clearKMap();

    int numVars = 4;
    drawKMap(numVars);
    LogicVisualizer::setUpTruthTable(ui->truthTableKmap, numVars);

    ui->spinVars_2->setValue(1);
    ui->cbNumVars->setCurrentIndex(3);

    ui->txtResultK->setPlainText("");
}


void MainWindow::on_btnClear_2_clicked()
{
    ui->txtResult->setPlainText("");
    ui->txtInput->setText("");
}

