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
}

MainWindow::~MainWindow()
{
    delete ui;
}

// qlistwidget text -> sensor object -> vector
QVector<Sensor> MainWindow::getSensorsFromUi() const
{
    QVector<Sensor> sensors;

    int totalItems = ui->listSensor->count();
    for (int i = 0; i < totalItems; ++i)
    {
        QListWidgetItem* item = ui->listSensor->item(i);

        if (item)
        {

            QString text = item->text();
            QStringList parts = text.split(" | ");
            if (parts.size() != 3) continue;

            Sensor sensor;
            sensor.name = parts[0];
            sensor.ip = parts[1];
            sensor.port = parts[2].toInt();

            sensors.append(sensor);
        }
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
}

//=================================
void MainWindow::on_btnAdd_clicked()
{
    QString s_name = ui->txtName->text();
    QString ip_add = ui->txtIp->text();
    QString port_number =  ui->txtPort->text();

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

    //--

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
}

