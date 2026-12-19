#include "HospitalController.h"

HospitalController::HospitalController(HospitalService& hospitalService)
	: service(hospitalService) {}

ActionResult HospitalController::addPatient(const std::string& name, int age, const std::string& gender, int severityLevel, const std::string& diagnosis, const std::string& status, int assignedDoctorId)
{
    std::string cleanName = trim(name);
    std::string cleanDiagnosis = trim(diagnosis);

    if (cleanName.empty()) {
        return { false, "Patient name cannot be empty." };
    }
    if (cleanDiagnosis.empty()) {
        return { false, "Diagnosis cannot be empty." };
    }
    if (containsPipe(cleanName) || containsPipe(cleanDiagnosis)) {
        return { false, "Text fields cannot contain the '|' character." };
    }

    if (age <= 0 || age > 120) {
        return { false, "Age must be between 1 and 120." };
    }
    if (gender != "Male" && gender != "Female") {
        return { false, "Please select a valid gender (Male or Female)." };
    }
    if (severityLevel < 1 || severityLevel > 5) {
        return { false, "Severity level must be between 1 and 5." };
    }

    if (status != "In ER" && status != "Admitted") {
        return { false, "Invalid status. Must be 'In ER' or 'Admitted'." };
    }

    if (status == "Admitted") {
        if (assignedDoctorId <= 0) {
            return { false, "An admitted patient must be assigned to a doctor." };
        }
        Doctor* doc = service.findDoctorById(assignedDoctorId);
        if (doc == nullptr) {
            return { false, "Selected doctor does not exist." };
        }
        if (!doc->getIsAvailable()) {
            return { false, "Selected doctor is currently unavailable." };
        }
    }

    Patient created = service.registerPatient(cleanName, age, gender, severityLevel,
        cleanDiagnosis, status, assignedDoctorId);

    return { true, "Patient '" + created.getName() + "' registered successfully with ID: " + std::to_string(created.getId()) };
}

ActionResult HospitalController::processNextEmergency(const std::string& decision, int doctorId)
{
    if (service.peekNextEmergency() == nullptr) {
        return { false, "Emergency queue is currently empty." };
    }
    if (decision != "Admitted" && decision != "Discharged") {
        return { false, "Decision must be either 'Admitted' or 'Discharged'." };
    }
    if (doctorId <= 0) {
        return { false, "Please select a valid doctor to treat the patient." };
    }

    Doctor* doc = service.findDoctorById(doctorId);
    if (doc == nullptr) {
        return { false, "Selected doctor was not found." };
    }
    if (!doc->getIsAvailable()) {
        return { false, "Selected doctor is not available right now." };
    }

    Patient treated;
    if (service.treatNextEmergencyPatient(decision, doctorId, treated)) {
        return { true, "Patient '" + treated.getName() + "' (ID: " + std::to_string(treated.getId()) + ") is now " + decision + "." };
    }

    return { false, "Failed to process emergency patient." };
}

ActionResult HospitalController::dischargePatientFromWard(int patientId)
{
    if (patientId <= 0) {
            return { false, "Please enter a valid Patient ID." };
        }

        if (service.dischargeWardPatient(patientId)) {
            return { true, "Patient ID " + std::to_string(patientId) + " discharged from ward successfully." };
        }

        return { false, "Patient ID " + std::to_string(patientId) + " was not found in the ward." };
}
ActionResult HospitalController::addDoctor(const std::string& name,
                                           const std::string& gender, const std::string& specialty)
{
    std::string cleanName = trim(name);
    std::string cleanSpecialty = trim(specialty);
    if (cleanName.empty()) {
        return { false, "Doctor name cannot be empty." };
    }
    if (cleanName.substr(0, 3) != "Dr.")
    {
        cleanName = "Dr. " + cleanName;
    }
    if (cleanSpecialty.empty())
    {
        return { false, "Specialty cannot be empty." };
    }
    if (containsPipe(cleanName) || containsPipe(cleanSpecialty)) {
        return { false, "Text fields cannot contain the '|' character." };
    }

    if (gender != "Male" && gender != "Female") {
        return { false, "Please select a valid gender (Male or Female)." };
    }
    Doctor created = service.registerDoctor(name, gender, specialty);

    return { true, "Doctor" + created.getName() + "' registered successfully with ID: " + std::to_string(created.getId()) };
}
ActionResult HospitalController::deleteDoctorById(int doctorId)
{
    if (doctorId <= 0)
    {
        return { false, "Invalid Doctor ID" };
    }
    bool d = service.deleteDoctorById(doctorId);
    if (!d)
    {
        return {d, "Doctor not found" };
    }
    return { d, "Doctor Deleted successfully" };
}
Patient* HospitalController::searchPatient(int patientId)
{
    if (patientId <= 0)
    {
        return nullptr;
    }
    return service.findPatientById(patientId);
}

void HospitalController::fetchAllPatients(My_Vector<Patient>& outList) const
{
    service.getAllPatients(outList);
}

void HospitalController::fetchERQueue(My_Vector<Patient>& outList) const
{
    service.getEmergencyQueueList(outList);
}

void HospitalController::fetchWardPatients(My_Vector<Patient>& outList) const
{
    service.getWardPatientsList(outList);
}

void HospitalController::fetchDoctors(My_Vector<Doctor>& outList) const
{
    service.getDoctorsList(outList);
}

Patient* HospitalController::getNextEmergencyPatient()
{
    return service.peekNextEmergency();
}

void HospitalController::getDashboardStats(int& totalPatients, int& erCount, int& wardCount) const
{
    totalPatients = service.getTotalPatientsCount();
    erCount = service.getERCount();
    wardCount = service.getWardCount();
}

std::string HospitalController::trim(const std::string& str) const
{
	size_t first = str.find_first_not_of(" \t\n\r");
	if (first == std::string::npos) return "";
	size_t last = str.find_last_not_of(" \t\n\r");
	return str.substr(first, (last - first + 1));
}

bool HospitalController::containsPipe(const std::string& str) const
{
	return str.find("|") != std::string::npos;
}
