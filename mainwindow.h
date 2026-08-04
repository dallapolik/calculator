#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLineEdit>

// Просто forward declaration кнопки
class QPushButton;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onButton0Clicked();
    void onButton1Clicked();
    void onButton2Clicked();
    void onButton3Clicked();
    void onButton4Clicked();
    void onButton5Clicked();
    void onButton6Clicked();
    void onButton7Clicked();
    void onButton8Clicked();
    void onButton9Clicked();
    void onButtonOpenedBracketClicked();
    void onButtonClosedBracketClicked();
    void onButtonBackSpaceClicked();
    void onButtonPlusClicked();
    void onButtonMinusClicked();
    void onButtonMultiplicationClicked();
    void onButtonDivisionClicked();
    void onButtonEqualClicked();
    void onButtonPointClicked();
    void onButtonDegreeClicked();

private:
    QLineEdit *display;

    struct btn_parameters{
        const char* txt;
        double x, y, w, h;
        void (MainWindow::*ptr)();
    };
    std::vector<std::pair<QPushButton*, btn_parameters>> buttons;
    std::map<const char*, void (MainWindow::*)()> btnslots = {{"0", &MainWindow::onButton0Clicked},
                                                            {"1", &MainWindow::onButton1Clicked},
                                                            {"2", &MainWindow::onButton2Clicked},
                                                            {"3", &MainWindow::onButton3Clicked},
                                                            {"4", &MainWindow::onButton4Clicked},
                                                            {"5", &MainWindow::onButton5Clicked},
                                                            {"6", &MainWindow::onButton6Clicked},
                                                            {"7", &MainWindow::onButton7Clicked},
                                                            {"8", &MainWindow::onButton8Clicked},
                                                            {"9", &MainWindow::onButton9Clicked},
                                                            {"(", &MainWindow::onButtonOpenedBracketClicked},
                                                            {")", &MainWindow::onButtonClosedBracketClicked},
                                                            {"#", &MainWindow::onButtonBackSpaceClicked},
                                                            {"+", &MainWindow::onButtonPlusClicked},
                                                            {"-", &MainWindow::onButtonMinusClicked},
                                                            {"*", &MainWindow::onButtonMultiplicationClicked},
                                                            {"/", &MainWindow::onButtonDivisionClicked},
                                                            {"=", &MainWindow::onButtonEqualClicked},
                                                            {".", &MainWindow::onButtonPointClicked},
                                                            {"^", &MainWindow::onButtonDegreeClicked},};


    void setupUI();
    void fill();
    QString digitbtnStyle() const;
    QString operationsbtnStyle() const;
    QString centralWidgetStyle() const;
    void applyBtnStyle(QPushButton *btn, bool isdigit);
    void addButton(const btn_parameters& pars);
    void updateDisplayFontSize();
};

#endif // MAINWINDOW_H