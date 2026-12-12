#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // 1. Связываем каждый чекбокс с его виджетом на форме
    widgetMap[ui->checkBox]   = ui->timeEdit;
    widgetMap[ui->checkBox_2] = ui->progressBar;
    widgetMap[ui->checkBox_3] = ui->label;



    // 2. Включаем галочки при запуске и подключаем все чекбоксы к одному слоту
    for (QCheckBox *cb : widgetMap.keys()) {
        cb->setChecked(true);
        connect(cb, &QCheckBox::toggled, this, &MainWindow::onCheckBoxToggled);
    }
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_pushButton_clicked()
{
    QTextEdit* textEditLef = ui->textEdit_2;
    QTextEdit* textEditRig = ui->textEdit;
    QPushButton* pushButton = ui->pushButton;
    if (pushButton->text() == "--->"){
        pushButton->setText("<---");
    } else {
        pushButton->setText("--->");
    }

    QString temp = textEditLef->toPlainText();
    textEditLef->setPlainText(textEditRig->toPlainText());
    textEditRig->setText(temp);
}

void MainWindow::onCheckBoxToggled(bool checked)
{
    // Определяем, какой именно чекбокс нажал пользователь
    QCheckBox *senderCheckBox = qobject_cast<QCheckBox*>(sender());

    // Показываем или прячем привязанный к нему виджет
    if (senderCheckBox && widgetMap.contains(senderCheckBox)) {
        widgetMap[senderCheckBox]->setVisible(checked);
    }
}
