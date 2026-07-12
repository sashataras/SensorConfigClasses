#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "sensorconfigmanager.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    QVector<Sensor> getSensorsFromUi() const;
    void displaySensors(const QVector<Sensor>& sensors);


private slots:
    void on_btnAdd_clicked();

    void on_btnSave_clicked();

    void on_btnLoad_clicked();

    void on_btnDelete_clicked();

    void updateProgress();
    void updateIpFormatting();

private:
    Ui::MainWindow *ui;
    SensorConfigManager m_configManager; //owns one manager
};
#endif // MAINWINDOW_H
