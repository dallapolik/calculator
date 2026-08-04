#include "mainwindow.h"

#include <QPushButton>
#include <QVBoxLayout>
#include <QMessageBox>
#include "QFont"
#include "Poliz.h"


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), display(nullptr)
{
    setFixedSize(500, 800);
    setWindowTitle("Calculator");
    fill();
    setupUI();
}

MainWindow::~MainWindow()
{

}

void MainWindow::fill(){
    btn_parameters a;
    for(auto& i : btnslots){
        a.txt = i.first;
        a.x = -1, a.y = -1, a.w = (this->width() * 4. / 5) / 4, a.h = a.w;
        a.ptr = i.second;
        buttons.push_back(std::make_pair(nullptr, a));
    }

    std::vector<std::pair<QPushButton*, btn_parameters>> hlp = buttons;

    for(int i = 0; i < hlp.size(); ++i){
        if(*hlp[i].second.txt == '^'){
            buttons[0] = hlp[i];
        } else if(*hlp[i].second.txt == '7'){
            buttons[1] = hlp[i];
        } else if(*hlp[i].second.txt == '4'){
            buttons[2] = hlp[i];
        } else if(*hlp[i].second.txt == '1'){
            buttons[3] = hlp[i];
        } else if(*hlp[i].second.txt == '('){
            buttons[4] = hlp[i];
        } else if(*hlp[i].second.txt == '0'){
            buttons[5] = hlp[i];
        } else if(*hlp[i].second.txt == '8'){
            buttons[6] = hlp[i];
        } else if(*hlp[i].second.txt == '5'){
            buttons[7] = hlp[i];
        } else if(*hlp[i].second.txt == '2'){
            buttons[8] = hlp[i];
        } else if(*hlp[i].second.txt == ')'){
            buttons[9] = hlp[i];
        } else if(*hlp[i].second.txt == '.'){
            buttons[10] = hlp[i];
        } else if(*hlp[i].second.txt == '9'){
            buttons[11] = hlp[i];
        } else if(*hlp[i].second.txt == '6'){
            buttons[12] = hlp[i];
        } else if(*hlp[i].second.txt == '3'){
            buttons[13] = hlp[i];
        } else if(*hlp[i].second.txt == '#'){
            buttons[14] = hlp[i];
        } else if(*hlp[i].second.txt == '='){
            buttons[15] = hlp[i];
        } else if(*hlp[i].second.txt == '/'){
            buttons[16] = hlp[i];
        } else if(*hlp[i].second.txt == '*'){
            buttons[17] = hlp[i];
        } else if(*hlp[i].second.txt == '-'){
            buttons[18] = hlp[i];
        } else if(*hlp[i].second.txt == '+'){
            buttons[19] = hlp[i];
        }
    }

    for(auto& i : hlp){
        delete i.first;
    }
}

QString MainWindow::digitbtnStyle() const{
    return         "QPushButton {"
           "   background-color: #620a69;"
           "   color: white;"
           "   border: none;"
           "   border-radius: 10px;"
           "   font-size: 30px;"
           "}"
           "QPushButton:hover {"
           "   background-color: #b611c2;"
           "}"
           "QPushButton:pressed {"
           "   background-color: #e507f5;"
           "}";
}

QString MainWindow::operationsbtnStyle() const{
    return         "QPushButton {"
           "   background-color: #e8720c;"
           "   color: white;"
           "   border: none;"
           "   border-radius: 10px;"
           "   font-size: 30px;"
           "}"
           "QPushButton:hover {"
           "   background-color: #bd6111;"
           "}"
           "QPushButton:pressed {"
           "   background-color: #ed9242;"
           "}";
}

QString MainWindow::centralWidgetStyle() const{
    return "QWidget {"
           "   background-color: #1a1a2e;"
           "   background-gradient: qlineargradient(x1:0, y1:0, x2:1, y2:1,"
           "                                       stop:0 #1a1a2e, stop:1 #16213e);"
           "   border: 2px solid #0f3460;"
           "   border-radius: 15px;"
           "   padding: 10px;"
           "}";
}

void MainWindow::applyBtnStyle(QPushButton *btn, bool isdigit){
    if(isdigit) btn->setStyleSheet(digitbtnStyle());
    else btn->setStyleSheet(operationsbtnStyle());
}

void MainWindow::addButton(const btn_parameters& pars){
    QPushButton *btn = new QPushButton(pars.txt, this);
    btn->move(pars.x, pars.y);
    btn->setFixedSize(pars.w, pars.h);
    if(*pars.txt >= '0' and *pars.txt <= '9'){
        applyBtnStyle(btn, 1);
    } else{
        applyBtnStyle(btn, 0);
    }
    connect(btn, &QPushButton::clicked, this, pars.ptr);

    for(auto& i : buttons){
        if(i.second.txt == pars.txt){
            i.first = btn;
            break;
        }
    }
}

void MainWindow::setupUI()
{
    QWidget *centralWidget = new QWidget(this);
    centralWidget->setStyleSheet(centralWidgetStyle());
    setCentralWidget(centralWidget);

    display = new QLineEdit(centralWidget); // было this
    display->setText("0");
    display->setReadOnly(1);
    display->setAlignment(Qt::AlignRight);
    display->setGeometry(30, 90, 440, 100);
    display->setStyleSheet(
        "QLineEdit {"
        "   background-color: #1a1a2e;"
        "   color: #ad0dd9;"
        "   font-weight: bold;"
        "   border: 2px solid #1a1a2e;"
        "   border-radius: 10px;"
        "   padding: 10px;"
        "}"
        );

    QFont font = display->font();
    font.setPointSize(58);
    display->setFont(font);


    int sz = buttons[0].second.h;
    int ht = this->height(), wd = this->width();
    for(int j = 0; j <= 3; ++j){
        for(int i = 0; i <= 4; ++i){
            buttons[j * 5 + i].second.x = (j + 1) * (sz + (long double)(wd - sz * 4) / 5) - sz;
            buttons[j * 5 + i].second.y = ht - (i + 1) * (sz + (long double)(wd - sz * 4) / 5);
            addButton(buttons[j * 5 + i].second);
        }
    }

}

void MainWindow::updateDisplayFontSize(){
    int textWidth = display->fontMetrics().horizontalAdvance(display->text());
    int displayWidth = display->width() - 30;


    if(textWidth > displayWidth){
        QFont font = display->font();
        int currSize = font.pointSize();


        while(textWidth > displayWidth and currSize > 8){
            currSize--;
            font.setPointSize(currSize);
            display->setFont(font);
            textWidth = display->fontMetrics().horizontalAdvance(display->text());

        }
        qDebug() << textWidth << displayWidth << currSize;
    } else{
        QFont font = display->font();
        int currSize = font.pointSize();

        while(currSize <= 58){
            font.setPointSize(currSize + 1);
            textWidth = QFontMetrics(font).horizontalAdvance(display->text());

            if(textWidth > displayWidth){
                break;
            }

            currSize++;
        }

        font.setPointSize(currSize - 1);
        display->setFont(font);
    }
}

void MainWindow::onButton0Clicked()
{
    QString expression = display->text();
    if(expression == "0"){
        display->setText("0");
    } else{
        display->setText(expression + "0");
    }
    updateDisplayFontSize();
}
void MainWindow::onButton1Clicked()
{
    QString expression = display->text();
    if(expression == "0"){
        display->setText("1");
    } else{
        display->setText(expression + "1");
    }
    updateDisplayFontSize();
}
void MainWindow::onButton2Clicked()
{
    QString expression = display->text();
    if(expression == "0"){
        display->setText("2");
    } else{
        display->setText(expression + "2");
    }
    updateDisplayFontSize();
}
void MainWindow::onButton3Clicked()
{
    QString expression = display->text();
    if(expression == "0"){
        display->setText("3");
    } else{
        display->setText(expression + "3");
    }
    updateDisplayFontSize();
}
void MainWindow::onButton4Clicked()
{
    QString expression = display->text();
    if(expression == "0"){
        display->setText("4");
    } else{
        display->setText(expression + "4");
    }
    updateDisplayFontSize();
}
void MainWindow::onButton5Clicked()
{
    QString expression = display->text();
    if(expression == "0"){
        display->setText("5");
    } else{
        display->setText(expression + "5");
    }
    updateDisplayFontSize();
}
void MainWindow::onButton6Clicked()
{
    QString expression = display->text();
    if(expression == "0"){
        display->setText("6");
    } else{
        display->setText(expression + "6");
    }
    updateDisplayFontSize();
}
void MainWindow::onButton7Clicked()
{
    QString expression = display->text();
    if(expression == "0"){
        display->setText("7");
    } else{
        display->setText(expression + "7");
    }
    updateDisplayFontSize();
}
void MainWindow::onButton8Clicked()
{
    QString expression = display->text();
    if(expression == "0"){
        display->setText("8");
    } else{
        display->setText(expression + "8");
    }
    updateDisplayFontSize();
}
void MainWindow::onButton9Clicked()
{
    QString expression = display->text();
    if(expression == "0"){
        display->setText("9");
    } else{
        display->setText(expression + "9");
    }
    updateDisplayFontSize();
}
void MainWindow::onButtonOpenedBracketClicked()
{
    QString expression = display->text();
    if(expression == "0"){
        display->setText("(");
    } else{
        display->setText(expression + "(");
    }
    updateDisplayFontSize();
}
void MainWindow::onButtonClosedBracketClicked()
{
    QString expression = display->text();
    if(expression == "0"){
        display->setText(")");
    } else{
        display->setText(expression + ")");
    }
    updateDisplayFontSize();
}
void MainWindow::onButtonBackSpaceClicked()
{
    //QMessageBox::information(this, "Клик", "Кнопка # нажата!");
    QString expression = display->text();
    if(expression == "0"){
        display->setText("0");
    } else{
        expression = expression.left(expression.size() - 1);
        if(expression.size() == 0){
            display->setText("0");
        } else{
            display->setText(expression);
        }
    }
    updateDisplayFontSize();
}
void MainWindow::onButtonPlusClicked()
{
    QString expression = display->text();
    if(expression == "0"){
        display->setText("+");
    } else{
        display->setText(expression + "+");
    }
    updateDisplayFontSize();
}
void MainWindow::onButtonMinusClicked()
{
    QString expression = display->text();
    if(expression == "0"){
        display->setText("-");
    } else{
        display->setText(expression + "-");
    }
    updateDisplayFontSize();
}
void MainWindow::onButtonMultiplicationClicked()
{
    QString expression = display->text();
    if(expression == "0"){
        display->setText("*");
    } else{
        display->setText(expression + "*");
    }
    updateDisplayFontSize();
}
void MainWindow::onButtonDivisionClicked()
{
    QString expression = display->text();
    if(expression == "0"){
        display->setText("/");
    } else{
        display->setText(expression + "/");
    }
    updateDisplayFontSize();
}
void MainWindow::onButtonEqualClicked()
{
    Poliz exp(display->text().toStdString());
    long double ans = exp.getValue();
    std::string ansstr = std::to_string(ans);
    while(ansstr[ansstr.size() - 1] == '0' and std::find(ansstr.begin(), ansstr.end(), '.') != ansstr.end()){
        ansstr = ansstr.substr(0, ansstr.size() - 1);
    }
    if(ansstr[ansstr.size() - 1] == '.'){
        ansstr = ansstr.substr(0, ansstr.size() - 1);
    }
    display->setText(QString::fromStdString(ansstr));
    updateDisplayFontSize();
}
void MainWindow::onButtonPointClicked()
{
    QString expression = display->text();
    display->setText(expression + ".");
    updateDisplayFontSize();
}
void MainWindow::onButtonDegreeClicked()
{
    QString expression = display->text();
    if(expression == "0"){
        display->setText("^");
    } else{
        display->setText(expression + "^");
    }
    updateDisplayFontSize();
}
