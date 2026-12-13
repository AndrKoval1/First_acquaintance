#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // связка чекбоксов с виджетом
    widgetMap[ui->checkBox]   = ui->timeEdit;
    widgetMap[ui->checkBox_2] = ui->progressBar;
    widgetMap[ui->checkBox_3] = ui->label;

    // подключение чекбоксов к одному слоту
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
    QCheckBox *senderCheckBox = qobject_cast<QCheckBox*>(sender());

    if (senderCheckBox && widgetMap.contains(senderCheckBox)) {
        widgetMap[senderCheckBox]->setVisible(checked);
    }
}
