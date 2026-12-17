#include "Patient.h"

int Patient::getId() const
{
	return id;
}

std::string Patient::getName() const
{
	return name;
}

int Patient::getAge() const
{
	return age;
}

std::string Patient::getGender() const
{
	return gender;
}

int Patient::getSeverityLevel() const
{
	return severityLevel;
}

std::string Patient::getDiagnosis() const
{
	return diagnosis;
}

std::string Patient::getStatus() const
{
	return status;
}

int Patient::getAssignedDoctorId() const
{
	return assignedDoctorId;;
}

void Patient::setSeverityLevel(int level)
{
	severityLevel = level;
}

void Patient::setDiagnosis(std::string diag)
{
	diagnosis = diag;
}

void Patient::setStatus(std::string stat)
{
	status = stat;
}

void Patient::setAssignedDoctorId(int assig)
{
	assignedDoctorId = assig;
}

bool Patient::operator>(const Patient& other)
{
	return this->id > other.id;
}

bool Patient::operator<(const Patient& other)
{
	return this->id < other.id;
}

bool Patient::operator==(const Patient& other)
{
	return this->id == other.id;
}

Patient::~Patient()
{
}
