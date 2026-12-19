#include "HospitalService.h"

void HospitalService::incrementDoctorCases(int doctorId)
{
	if (doctorId < 0)return;

	My_Vector<Doctor>& docs = db.getDoctors();
	for (int i = 0; i < docs.getSize(); ++i)
	{
		if (docs.get(i).getId() == doctorId)
		{
            Doctor& d = docs.get(i);
			d.setPatientsHandled(d.getPatientsHandled() + 1);
			break;
		}
	}
}

HospitalService::HospitalService(HospitalDatabase& database): db(database)
{
}

Patient HospitalService::registerPatient(const std::string& name, int age, const std::string& gender,
	int severityLevel, const std::string& diagnosis,
	const std::string& status, int assignedDoctorId)
{
	int newId = db.generatePatientId();
	Patient newPatient(newId, name, age, gender, severityLevel, diagnosis, status, assignedDoctorId);

	db.getAllPatients().insert(newPatient);

	if (status == "In ER")
	{
		db.getEmergencyQueue().enqueue(newPatient);
	}
	else if (status == "Admitted")
	{
		db.getAdmittedPatients().insertAtEnd(newPatient);
	}

	db.saveToFile();
	return newPatient;
}
Doctor HospitalService::registerDoctor(const std::string& name, const std::string& gender, const std::string& specialty)
{
    int newId = db.generateDoctorId();

    Doctor newDoctor(newId, name, gender, specialty, true, 0);
    db.getDoctors().push_back(newDoctor);

    db.saveToFile();
    return newDoctor;
}
bool HospitalService::deleteDoctorById(int doctorId)
{
    return db.deleteDoctorById(doctorId);
}
bool HospitalService::treatNextEmergencyPatient(const std::string& newStatus, int doctorId, Patient& treatedPatient)
{
	if (!db.getEmergencyQueue().dequeue(treatedPatient))
	{
		return false;
	}

	treatedPatient.setStatus(newStatus);
	if (doctorId > 0)
	{
		treatedPatient.setAssignedDoctorId(doctorId);
	}

	Patient* archived = db.getAllPatients().search(treatedPatient.getId());
	if (archived != nullptr)
	{
		archived->setStatus(newStatus);
		if (doctorId > 0)
		{
			archived->setAssignedDoctorId(doctorId);
		}
	}

	if (newStatus == "Admitted")
	{
		db.getAdmittedPatients().insertAtEnd(treatedPatient);
	}

	incrementDoctorCases(doctorId);
	db.saveToFile();
	return true;
}

bool HospitalService::dischargeWardPatient(int patientId)
{
	if (!db.getAdmittedPatients().dischargePatient(patientId))
	{
		return false;
	}

	Patient* archived = db.getAllPatients().search(patientId);
	if (archived != nullptr)
	{
		archived->setStatus("Discharged");
	}

	db.saveToFile();
	return true;
}

Patient* HospitalService::findPatientById(int patientId)
{
	return db.getAllPatients().search(patientId);
}

void HospitalService::getAllPatients(My_Vector<Patient>& outList) const
{
	db.getAllPatients().toVector(outList);
}

void HospitalService::getEmergencyQueueList(My_Vector<Patient>& outList) const
{
	db.getEmergencyQueue().toVector(outList);
}

void HospitalService::getWardPatientsList(My_Vector<Patient>& outList) const
{
	db.getAdmittedPatients().toVector(outList);
}

void HospitalService::getDoctorsList(My_Vector<Doctor>& outList) const
{
	My_Vector<Doctor>& docs = db.getDoctors();
	for (int i = 0; i < docs.getSize(); ++i)
	{
		outList.push_back(docs.get(i));
	}
}

Doctor* HospitalService::findDoctorById(int doctorId)
{
	My_Vector<Doctor>& docs = db.getDoctors();
	for (int i = 0; i < docs.getSize(); ++i)
	{
		if (docs.get(i).getId() == doctorId)
		{
			static Doctor tempDoc;
			tempDoc = docs.get(i);
			return &tempDoc;
		}
	}
	return nullptr;
}

Patient* HospitalService::peekNextEmergency()
{
	return db.getEmergencyQueue().peek();
}

int HospitalService::getTotalPatientsCount() const
{
	My_Vector<Patient> temp;
	db.getAllPatients().toVector(temp);
	return temp.getSize();
}

int HospitalService::getERCount() const
{
	return db.getEmergencyQueue().getSize();
}

int HospitalService::getWardCount() const
{
	return db.getAdmittedPatients().getsize();
}

