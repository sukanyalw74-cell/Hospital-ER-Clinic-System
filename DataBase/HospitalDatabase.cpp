#include "HospitalDatabase.h"
#include <fstream>
#include <sstream>

void HospitalDatabase::createDefaultData()
{
	doctors.push_back(Doctor(generateDoctorId(), "Dr. Ahmed Hassan", "Male", "Emergency", true, 0));
	doctors.push_back(Doctor(generateDoctorId(), "Dr. Sara Mahmoed", "Female", "Cardiology", true, 0));
	doctors.push_back(Doctor(generateDoctorId(), "Dr. Omar Khaled", "Male", "Orthopedics", true, 0));
	doctors.push_back(Doctor(generateDoctorId(), "Dr. Mona Adel", "Female", "General Surgery", true, 0));

    Patient p1(generatePatientId(), "Ali Mohamed", 32, "Male", 5, "Chest Pain", "In ER", -1);
    allPatients.insert(p1);
    emergencyQueue.enqueue(p1);

    Patient p2(generatePatientId(), "Youssef Tarek", 24, "Male", 3, "Fractured Arm", "In ER", -1);
    allPatients.insert(p2);
    emergencyQueue.enqueue(p2);

    Patient p3(generatePatientId(), "Nourhan Ibrahim", 45, "Female", 2, "Post-Op Recovery", "Admitted", 4);
    allPatients.insert(p3);
    admittedPatients.insertAtEnd(p3);

    saveToFile();
}

HospitalDatabase::HospitalDatabase(const std::string& filePath)
{
	dataFilePath = filePath;
	nextPatientId = 101;
	nextDoctorId = 1;
	loadFromFile();
}

void HospitalDatabase::loadFromFile()
{
    std::ifstream file(dataFilePath);

    if (!file.is_open()) {
        createDefaultData();
        return;
    }

    clearAll();
    std::string line;

    while (std::getline(file, line)) {
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string type;
        std::getline(ss, type, '|');

        if (type == "D") {
            std::string name, gender, specialty, availStr, handledStr;
            std::getline(ss, name, '|');
            std::getline(ss, gender, '|');
            std::getline(ss, specialty, '|');
            std::getline(ss, availStr, '|');
            std::getline(ss, handledStr, '|');

            bool isAvail = (availStr == "1");
            int handled = std::stoi(handledStr);

            doctors.push_back(Doctor(generateDoctorId(), name, gender, specialty, isAvail, handled));
        }
        else if (type == "P") {
            std::string name, ageStr, gender, sevStr, diagnosis, status, docIdStr;
            std::getline(ss, name, '|');
            std::getline(ss, ageStr, '|');
            std::getline(ss, gender, '|');
            std::getline(ss, sevStr, '|');
            std::getline(ss, diagnosis, '|');
            std::getline(ss, status, '|');
            std::getline(ss, docIdStr, '|');

            Patient p(
                generatePatientId(),
                name,
                std::stoi(ageStr),
                gender,
                std::stoi(sevStr),
                diagnosis,
                status,
                std::stoi(docIdStr)
            );

            allPatients.insert(p);
            if (status == "In ER") {
                emergencyQueue.enqueue(p);
            }
            else if (status == "Admitted") {
                admittedPatients.insertAtEnd(p);
            }
        }
    }
    file.close();
}

void HospitalDatabase::saveToFile() const
{
    std::ofstream file(dataFilePath);
    if (!file.is_open()) return;

    for (int i = 0; i < doctors.getSize(); i++) {
        file << "D|" << doctors.get(i).getName() << "|"
            << doctors.get(i).getGender() << "|"
            << doctors.get(i).getSpecialty() << "|"
            << (doctors.get(i).getIsAvailable() ? "1" : "0") << "|"
            << doctors.get(i).getPatientsHandled() << "\n";
    }

    My_Vector<Patient> patientsList;
    allPatients.toVector(patientsList);

    for (int i = 0; i < patientsList.getSize(); i++) {
        file << "P|" << patientsList.get(i).getName() << "|"
            << patientsList.get(i).getAge() << "|"
            << patientsList.get(i).getGender() << "|"
            << patientsList.get(i).getSeverityLevel() << "|"
            << patientsList.get(i).getDiagnosis() << "|"
            << patientsList.get(i).getStatus() << "|"
            << patientsList.get(i).getAssignedDoctorId() << "\n";
    }

    file.close();
}

bool HospitalDatabase::deleteDoctorById(int doctorId) {
    for (int i = 0; i < doctors.getSize(); i++) {
        if (doctors.get(i).getId() == doctorId) {
            doctors.removeAt(i);
            saveToFile();
            return true;
        }
    }
    return false;
}

AVL_Tree<Patient>& HospitalDatabase::getAllPatients()
{
    return allPatients;
}

EmergencyQueue<Patient>& HospitalDatabase::getEmergencyQueue()
{
    return emergencyQueue;
}

WardLinkedList<Patient>& HospitalDatabase::getAdmittedPatients()
{
    return admittedPatients;
}

My_Vector<Doctor>& HospitalDatabase::getDoctors()
{
    return doctors;
}

int HospitalDatabase::generatePatientId()
{
   return nextPatientId++;
}

int HospitalDatabase::generateDoctorId()
{
    return nextDoctorId++;
}

void HospitalDatabase::clearAll()
{
    allPatients.clear();
    emergencyQueue.clear();
    admittedPatients.clear();
    doctors.clear();
    nextPatientId = 101;
    nextDoctorId = 1;
}
