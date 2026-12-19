#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableWidget>
#include <QPushButton>

//#include "../DataBase/HospitalDatabase.h"
//#include "../Services/HospitalService.h"
#include "../Controller/HospitalController.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_btnNavDashboard_clicked();
    void on_btnNavRegister_clicked();
    void on_btnNavArchive_clicked();
    void on_btnNavWards_clicked();

    void on_btnRegister_clicked();
    void on_btnTreatNext_clicked();
    void on_btnSearch_clicked();
    void on_btnShowAll_clicked();
    void on_btnDischarge_clicked();
    void on_tableWardPatients_cellClicked(int row, int column);

    void on_btnAddDoctor_clicked();
    void on_btnDeleteDoctor_clicked();
    void on_tableDoctors_cellClicked(int row, int column);

private:
    Ui::MainWindow *ui;

    HospitalDatabase db;
    HospitalService service;
    HospitalController controller;

    void setActiveNavButton(QPushButton* activeBtn);
    void refreshAllUI();
    void populatePatientTable(QTableWidget* table, const My_Vector<Patient>& list);
    void populateDoctorsTable();
    void populateDoctorComboBoxes();
};

#endif // MAINWINDOW_H
