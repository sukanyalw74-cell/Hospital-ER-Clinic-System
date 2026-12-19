#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <QHeaderView>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , service(db)
    , controller(service)
{
    ui->setupUi(this);
    this->setWindowTitle("Hospital ER & Clinic Management System");

    QList<QTableWidget*> tables = { ui->tableERQueue, ui->tableAllPatients, ui->tableWardPatients, ui->tableDoctors };
    for (QTableWidget* t : tables) {
        t->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        t->setEditTriggers(QAbstractItemView::NoEditTriggers);
        t->setSelectionBehavior(QAbstractItemView::SelectRows);
    }

    ui->stackedWidget->setCurrentIndex(0);
    setActiveNavButton(ui->btnNavDashboard);

    populateDoctorComboBoxes();
    refreshAllUI();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::setActiveNavButton(QPushButton* activeBtn)
{
    QList<QPushButton*> navBtns = { ui->btnNavDashboard, ui->btnNavRegister, ui->btnNavArchive, ui->btnNavWards };
    for (QPushButton* btn : navBtns) {
        if (btn == activeBtn) {
            btn->setStyleSheet("background-color: #2563EB; color: #FFFFFF; text-align: left; padding: 12px 20px; font-size: 14px; font-weight: bold; border-radius: 8px; margin: 4px 10px;");
        } else {
            btn->setStyleSheet("background-color: transparent; color: #9CA3AF; text-align: left; padding: 12px 20px; font-size: 14px; font-weight: bold; border-radius: 8px; margin: 4px 10px;");
        }
    }
}

void MainWindow::on_btnNavDashboard_clicked() {
    ui->stackedWidget->setCurrentIndex(0);
    setActiveNavButton(ui->btnNavDashboard);
    refreshAllUI();
}

void MainWindow::on_btnNavRegister_clicked() {
    ui->stackedWidget->setCurrentIndex(1);
    setActiveNavButton(ui->btnNavRegister);
}

void MainWindow::on_btnNavArchive_clicked() {
    ui->stackedWidget->setCurrentIndex(2);
    setActiveNavButton(ui->btnNavArchive);
    refreshAllUI();
}

void MainWindow::on_btnNavWards_clicked() {
    ui->stackedWidget->setCurrentIndex(3);
    setActiveNavButton(ui->btnNavWards);
    refreshAllUI();
}

void MainWindow::populateDoctorComboBoxes()
{
    ui->cmbRegisterDoctor->clear();
    ui->cmbERDoctor->clear();
    ui->cmbRegisterDoctor->addItem("None (-1)", -1);

    My_Vector<Doctor> docs;
    controller.fetchDoctors(docs);

    for (int i = 0; i < docs.getSize(); i++) {
        Doctor d = docs.get(i);
        QString label = QString("%1 - %2 (%3)").arg(d.getId()).arg(QString::fromStdString(d.getName())).arg(QString::fromStdString(d.getSpecialty()));
        ui->cmbRegisterDoctor->addItem(label, d.getId());
        ui->cmbERDoctor->addItem(label, d.getId());
    }
}

void MainWindow::populatePatientTable(QTableWidget* table, const My_Vector<Patient>& list)
{
    table->setRowCount(0);
    table->setColumnCount(8);
    table->setHorizontalHeaderLabels({"ID", "Name", "Age", "Gender", "Severity", "Diagnosis", "Status", "Doctor ID"});

    for (int i = 0; i < list.getSize(); i++) {
        Patient p = list.get(i);
        table->insertRow(i);
        table->setItem(i, 0, new QTableWidgetItem(QString::number(p.getId())));
        table->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(p.getName())));
        table->setItem(i, 2, new QTableWidgetItem(QString::number(p.getAge())));
        table->setItem(i, 3, new QTableWidgetItem(QString::fromStdString(p.getGender())));
        table->setItem(i, 4, new QTableWidgetItem(QString::number(p.getSeverityLevel())));
        table->setItem(i, 5, new QTableWidgetItem(QString::fromStdString(p.getDiagnosis())));
        table->setItem(i, 6, new QTableWidgetItem(QString::fromStdString(p.getStatus())));
        table->setItem(i, 7, new QTableWidgetItem(p.getAssignedDoctorId() == -1 ? "None" : QString::number(p.getAssignedDoctorId())));
    }
}

void MainWindow::populateDoctorsTable()
{
    My_Vector<Doctor> docs;
    controller.fetchDoctors(docs);

    ui->tableDoctors->setRowCount(0);
    ui->tableDoctors->setColumnCount(6);
    ui->tableDoctors->setHorizontalHeaderLabels({"ID", "Name", "Gender", "Specialty", "Available", "Cases Handled"});

    for (int i = 0; i < docs.getSize(); i++) {
        Doctor d = docs.get(i);
        ui->tableDoctors->insertRow(i);
        ui->tableDoctors->setItem(i, 0, new QTableWidgetItem(QString::number(d.getId())));
        ui->tableDoctors->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(d.getName())));
        ui->tableDoctors->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(d.getGender())));
        ui->tableDoctors->setItem(i, 3, new QTableWidgetItem(QString::fromStdString(d.getSpecialty())));
        ui->tableDoctors->setItem(i, 4, new QTableWidgetItem(d.getIsAvailable() ? "Yes" : "No"));
        ui->tableDoctors->setItem(i, 5, new QTableWidgetItem(QString::number(d.getPatientsHandled())));
    }
}

void MainWindow::refreshAllUI()
{
    int total = 0, er = 0, ward = 0;
    controller.getDashboardStats(total, er, ward);
    ui->lblTotalPatients->setText(QString::number(total));
    ui->lblERCount->setText(QString::number(er));
    ui->lblWardCount->setText(QString::number(ward));

    Patient* nextER = controller.getNextEmergencyPatient();
    if (nextER != nullptr) {
        ui->lblNextEmergency->setText(
            QString("ID: %1 | Name: %2 | Age: %3 | Severity: %4/5 | Diagnosis: %5")
            .arg(nextER->getId())
            .arg(QString::fromStdString(nextER->getName()))
            .arg(nextER->getAge())
            .arg(nextER->getSeverityLevel())
            .arg(QString::fromStdString(nextER->getDiagnosis()))
        );
    } else {
        ui->lblNextEmergency->setText("Emergency Queue is currently empty.");
    }

    My_Vector<Patient> erList, allList, wardList;
    controller.fetchERQueue(erList);
    controller.fetchAllPatients(allList);
    controller.fetchWardPatients(wardList);

    populatePatientTable(ui->tableERQueue, erList);
    populatePatientTable(ui->tableAllPatients, allList);
    populatePatientTable(ui->tableWardPatients, wardList);
    populateDoctorsTable();
}

void MainWindow::on_btnRegister_clicked()
{
    std::string name = ui->txtName->text().toStdString();
    int age = ui->spinAge->value();
    std::string gender = ui->cmbGender->currentText().toStdString();
    int severity = ui->spinSeverity->value();
    std::string diagnosis = ui->txtDiagnosis->text().toStdString();
    std::string status = ui->cmbStatus->currentText().toStdString();
    int docId = ui->cmbRegisterDoctor->currentData().toInt();

    ActionResult res = controller.addPatient(name, age, gender, severity, diagnosis, status, docId);

    if (res.success) {
        QMessageBox::information(this, "Success", QString::fromStdString(res.message));
        ui->txtName->clear();
        ui->txtDiagnosis->clear();
        refreshAllUI();
        on_btnNavDashboard_clicked();
    } else {
        QMessageBox::warning(this, "Validation Error", QString::fromStdString(res.message));
    }
}

void MainWindow::on_btnTreatNext_clicked()
{
    std::string decision = ui->cmbERDecision->currentText().toStdString();
    int docId = ui->cmbERDoctor->currentData().toInt();

    ActionResult res = controller.processNextEmergency(decision, docId);

    if (res.success) {
        QMessageBox::information(this, "ER Processed", QString::fromStdString(res.message));
        refreshAllUI();
    } else {
        QMessageBox::warning(this, "Action Failed", QString::fromStdString(res.message));
    }
}

void MainWindow::on_btnSearch_clicked()
{
    bool ok;
    int id = ui->txtSearchId->text().toInt(&ok);
    if (!ok || id <= 0) {
        QMessageBox::warning(this, "Invalid Input", "Please enter a valid numeric Patient ID.");
        return;
    }

    Patient* found = controller.searchPatient(id);
    if (found != nullptr) {
        My_Vector<Patient> singleResult;
        singleResult.push_back(*found);
        populatePatientTable(ui->tableAllPatients, singleResult);
    } else {
        QMessageBox::information(this, "Not Found", "No patient found with ID: " + QString::number(id));
    }
}

void MainWindow::on_btnShowAll_clicked()
{
    ui->txtSearchId->clear();
    My_Vector<Patient> allList;
    controller.fetchAllPatients(allList);
    populatePatientTable(ui->tableAllPatients, allList);
}

void MainWindow::on_tableWardPatients_cellClicked(int row, int column)
{
    Q_UNUSED(column);
    QTableWidgetItem* idItem = ui->tableWardPatients->item(row, 0);
    if (idItem != nullptr) {
        ui->txtDischargeId->setText(idItem->text());
    }
}

void MainWindow::on_btnDischarge_clicked()
{
    bool ok;
    int id = ui->txtDischargeId->text().toInt(&ok);
    if (!ok || id <= 0) {
        QMessageBox::warning(this, "Invalid Input", "Please select a patient or enter a valid ID.");
        return;
    }

    ActionResult res = controller.dischargePatientFromWard(id);
    if (res.success) {
        QMessageBox::information(this, "Discharged", QString::fromStdString(res.message));
        ui->txtDischargeId->clear();
        refreshAllUI();
    } else {
        QMessageBox::warning(this, "Error", QString::fromStdString(res.message));
    }
}

void MainWindow::on_tableDoctors_cellClicked(int row, int column)
{
    Q_UNUSED(column);
    QTableWidgetItem* idItem = ui->tableDoctors->item(row, 0);
    if (idItem != nullptr) {
        ui->txtDeleteDoctorId->setText(idItem->text());
    }
}

void MainWindow::on_btnAddDoctor_clicked()
{
    std::string name = ui->txtDocName->text().toStdString();
    std::string gender = ui->cmbDocGender->currentText().toStdString();
    std::string specialty = ui->txtDocSpecialty->text().toStdString();

    ActionResult res = controller.addDoctor(name, gender, specialty);
    if (res.success) {
        QMessageBox::information(this, "Success", QString::fromStdString(res.message));
        ui->txtDocName->clear();
        ui->txtDocSpecialty->clear();
        populateDoctorComboBoxes();
        refreshAllUI();
    } else {
        QMessageBox::warning(this, "Validation Error", QString::fromStdString(res.message));
    }
}

void MainWindow::on_btnDeleteDoctor_clicked()
{
    bool ok;
    int id = ui->txtDeleteDoctorId->text().toInt(&ok);
    if (!ok || id <= 0) {
        QMessageBox::warning(this, "Invalid Input", "Please select a doctor from the table or enter a valid numeric ID.");
        return;
    }

    ActionResult res = controller.deleteDoctorById(id);
    if (res.success) {
        QMessageBox::information(this, "Deleted", QString::fromStdString(res.message));
        ui->txtDeleteDoctorId->clear();
        populateDoctorComboBoxes();
        refreshAllUI();
    } else {
        QMessageBox::warning(this, "Error", QString::fromStdString(res.message));
    }
}
