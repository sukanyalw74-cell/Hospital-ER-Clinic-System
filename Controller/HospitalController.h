#ifndef HOSPITAL_CONSTROLLER_H
#define HOSPITAL_CONSTROLLER_H

#include <string>
#include "..\Services\HospitalService.h"

struct ActionResult {
    bool success;
    std::string message;
};

class HospitalController
{
private:
    HospitalService& service;

    std::string trim(const std::string& str) const;
    bool containsPipe(const std::string& str) const;
public:
    HospitalController(HospitalService& hospitalService);

    ActionResult addPatient(const std::string& name, int age, const std::string& gender,
        int severityLevel, const std::string& diagnosis,
        const std::string& status, int assignedDoctorId);
    ActionResult addDoctor(const std::string& name, const std::string& gender,
              const std::string& specialty);
    ActionResult deleteDoctorById(int doctorId);

    ActionResult processNextEmergency(const std::string& decision, int doctorId);
    ActionResult dischargePatientFromWard(int patientId);
    Patient* searchPatient(int patientId);
    void fetchAllPatients(My_Vector<Patient>& outList) const;
    void fetchERQueue(My_Vector<Patient>& outList) const;
    void fetchWardPatients(My_Vector<Patient>& outList) const;
    void fetchDoctors(My_Vector<Doctor>& outList) const;
    Patient* getNextEmergencyPatient();
    void getDashboardStats(int& totalPatients, int& erCount, int& wardCount) const;
};

#endif
