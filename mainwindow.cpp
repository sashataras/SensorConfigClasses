#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QMessageBox>
#include <QIntValidator>
#include <QRegularExpression>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_configManager("sensors.json")
{
    ui->setupUi(this);
    ui->txtPort->setValidator(
        new QIntValidator(0, 65535, this)); //not able to type letters in there

    //prgBar that activates btnAdd after all three inputs filled out
    ui->prgBar->setRange(0, 3);
    ui->prgBar->setValue(0);
    ui->btnAdd->setEnabled(false);
    ui->txtIp->setMaxLength(15); //###.###.###.### is 15 chars

    connect(ui->txtName, &QLineEdit::textChanged, this, &MainWindow::updateProgress);
    connect(ui->txtIp,   &QLineEdit::textChanged, this, &MainWindow::updateIpFormatting);
    connect(ui->txtPort, &QLineEdit::textChanged, this, &MainWindow::updateProgress);
}

void MainWindow::updateProgress()
{
    int filled = 0;
    if (!ui->txtName->text().isEmpty()) ++filled;
    if (!ui->txtIp->text().isEmpty())   ++filled;
    if (!ui->txtPort->text().isEmpty()) ++filled;

    ui->prgBar->setValue(filled);
    ui->btnAdd->setEnabled(filled == 3);
}

void MainWindow::updateIpFormatting()
{
    QString text = ui->txtIp->text();

    // Split by dots, keep only digits in each octet
    QStringList parts = text.split('.');
    QStringList octets;
    for (const QString &part : parts) {
        QString digits;
        for (const QChar &c : part) {
            if (c.isDigit()) digits += c;
        }
        if (digits.size() > 3) digits = digits.left(3);
        octets.append(digits);
        if (octets.size() >= 4) break; // max 4 octets
    }

    QString formatted = octets.join('.');

    if (text != formatted) {
        ui->txtIp->blockSignals(true);
        ui->txtIp->setText(formatted);
        ui->txtIp->setCursorPosition(formatted.size());
        ui->txtIp->blockSignals(false);
    }

    updateProgress();
}

MainWindow::~MainWindow()
{
    delete ui;
}

// qlistwidget text -> sensor object -> vector
QVector<Sensor> MainWindow::getSensorsFromUi()
{
    QVector<Sensor> sensors;

    int totalItems = ui->listSensor->count();
    sensors.reserve(totalItems);
    int skipped = 0;

    for (int i = 0; i < totalItems; ++i)
    {
        QListWidgetItem* item = ui->listSensor->item(i);

        if (item)
        {
            QString text = item->text();
            QStringList parts = text.split(" | ");
            if (parts.size() != 3) { ++skipped; continue; }

            Sensor sensor;
            sensor.name = parts[0];
            sensor.ip = parts[1];
            sensor.port = parts[2].toInt();

            sensors.append(sensor);
        }
    }

    if (skipped > 0)
    {
        QMessageBox::warning(this, "Data Loss",
            QString("%1 sensor(s) had malformed data and were skipped.").arg(skipped));
    }

    return sensors;
}

//vector of sensors -> sensor -> qlistwidget
void MainWindow::displaySensors( const QVector<Sensor>& sensors)
{
    ui->listSensor->clear();

    for (const Sensor& sensor : sensors)
    {
        QString sensorString = QString("%1 | %2 | %3")
            .arg(sensor.name) //qstring
            .arg(sensor.ip) //qstring
            .arg(sensor.port); //int

        ui->listSensor->addItem(sensorString);

    }
    updateSensorCount();

}

//=================================
void MainWindow::on_btnAdd_clicked()
{
    QString s_name = ui->txtName->text();
    QString ip_add = ui->txtIp->text();
    QString port_number =  ui->txtPort->text();
    int port_val = port_number.toInt();

    if (port_val < 1 || port_val > 65535)
    {
        QMessageBox::warning(this, "Invalid Port",
                             "Port must be between 1 and 65535.");
        ui->txtPort->clear();
        return;
    }

    static const QRegularExpression ipRegex(
        R"(^((25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)\.){3}(25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)$)");
    if (!ipRegex.match(ip_add).hasMatch())
    {
        QMessageBox::warning(this, "Invalid IP",
                             "IP address must be in the format xxx.xxx.xxx.xxx "
                             "with each octet between 0 and 255.");
        ui->txtIp->clear();

        return;
    }

    QString sensor_obj = (QString("%1 | %2 | %3")
                              .arg(s_name, ip_add, port_number));

    ui->listSensor->addItem(sensor_obj);
    updateSensorCount();

    //--
    m_modified = true;
    ui->txtName->clear();
    ui->txtIp->clear();
    ui->txtPort->clear();
}

//QListWidget → QVector<Sensor> → SensorConfigManager
void MainWindow::on_btnSave_clicked()
{
    QVector<Sensor> sensors = getSensorsFromUi();

    if (!m_configManager.saveSensors(sensors))
    {
        QMessageBox::warning(this, "Error", "Could not save sensors.");
        return;
    }

    QMessageBox::information(this, "Saved", "Sensors saved.");
    m_modified = false;
}

//SensorConfigManager → QVector<Sensor> → QListWidget
void MainWindow::on_btnLoad_clicked()
{
    QVector<Sensor> sensors;

    if (!m_configManager.loadSensors(sensors))
    {
        QMessageBox::warning(this, "Error", "Could not load sensors.");
        return;
    }

    displaySensors(sensors);

    QMessageBox::information(this, "Loaded", "Sensors loaded.");
    m_modified = false;
}


void MainWindow::on_btnDelete_clicked()
{
    int index = ui->listSensor->currentRow();

    if (index == -1)
    {
        QMessageBox::warning(this, "Error", "Please select a sensor to delete.");
        return;
    }

    QListWidgetItem *item = ui->listSensor->takeItem(index);
    delete item;
    updateSensorCount();
    m_modified = true;
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    if (m_modified)
    {
        QMessageBox::StandardButton res = QMessageBox::question(
            this, "Save Changes", "Save before exiting?",
            QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel);

        if (res == QMessageBox::Yes) {
            on_btnSave_clicked();
            if (!m_modified) event->accept();
            else event->ignore();
        }
        else if (res == QMessageBox::No) { event->accept(); }
        else { event->ignore(); }
    }
}

void MainWindow::updateSensorCount()
{
    ui->lblCount->setText(QString::number(ui->listSensor->count()));
}
