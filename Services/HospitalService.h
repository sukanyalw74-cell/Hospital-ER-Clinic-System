#ifndef HOSPITAL_SERVICE_H
#define HOSPITAL_SERVICE_H

#include <string>
#include "..\DataBase\HospitalDatabase.h"

class HospitalService
{
private:
	HospitalDatabase& db;

	void incrementDoctorCases(int doctorId);
public:
	HospitalService(HospitalDatabase& database);
	Patient registerPatient(const std::string& name, int age, const std::string& gender,
		int severityLevel, const std::string& diagnosis,
		const std::string& status, int assignedDoctorId);
    Doctor registerDoctor(const std::string& name, const std::string& gender, const std::string& specialty);
    bool deleteDoctorById(int doctorId);

	bool treatNextEmergencyPatient(const std::string& newStatus, int doctorId, Patient& treatedPatient);

	bool dischargeWardPatient(int patientId);

	Patient* findPatientById(int patientId);

	void getAllPatients(My_Vector<Patient>& outList) const;
	void getEmergencyQueueList(My_Vector<Patient>& outList) const;
	void getWardPatientsList(My_Vector<Patient>& outList) const;
	void getDoctorsList(My_Vector<Doctor>& outList) const;

	Doctor* findDoctorById(int doctorId);
	Patient* peekNextEmergency();
	int getTotalPatientsCount() const;
	int getERCount() const;
	int getWardCount() const;
};

#endif
