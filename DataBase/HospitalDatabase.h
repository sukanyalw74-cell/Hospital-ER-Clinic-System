#ifndef HOSPITAL_DATABASE_H
#define HOSPITAL_DATABASE_H

#include <string>

#include "..\Models\Patient\Patient.h"
#include "..\Models\Doctor\Doctor.h"

#include "..\DataStructures\My_Vector.h"
#include "..\DataStructures\AVL_Tree.h"
#include "..\DataStructures\EmergencyQueue.h"
#include "..\DataStructures\WardLinkedList.h"

class HospitalDatabase
{
private:
	AVL_Tree<Patient> allPatients;
	EmergencyQueue<Patient> emergencyQueue;
	WardLinkedList<Patient> admittedPatients;
	My_Vector<Doctor> doctors;

	int nextPatientId;
	int nextDoctorId;
	std::string dataFilePath;

	void createDefaultData();
public:
	HospitalDatabase(const std::string& filePath = "hospital_data.txt");

	void loadFromFile();
	void saveToFile() const;

    bool deleteDoctorById(int doctorId);
	AVL_Tree<Patient>& getAllPatients();
	EmergencyQueue<Patient>& getEmergencyQueue();
	WardLinkedList<Patient>& getAdmittedPatients();
	My_Vector<Doctor>& getDoctors();

	int generatePatientId();
	int generateDoctorId();

	void clearAll();
};

#endif
