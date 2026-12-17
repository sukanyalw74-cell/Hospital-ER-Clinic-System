#include "Doctor.h"

Doctor::Doctor()
{
	id = 0;
	name = "";
	gender = "";
	specialty = "";
	isAvailable = true;
	patientsHandled = 0;
}

Doctor::Doctor(int id, std::string name, std::string gender, std::string specialty, bool isAvailable, int patientsHandled)
{
	this->id = id;
	this->name = name;
	this->gender = gender;
	this->specialty = specialty;
	this->isAvailable = isAvailable;
	this->patientsHandled = patientsHandled;
}

int Doctor::getId() const
{
	return id;
}

std::string Doctor::getName() const
{
	return name;
}

std::string Doctor::getGender() const
{
	return gender;
}

std::string Doctor::getSpecialty() const
{
	return specialty;
}

bool Doctor::getIsAvailable() const
{
	return isAvailable;
}

int Doctor::getPatientsHandled() const
{
	return patientsHandled;
}

void Doctor::setSpecialty(std::string spec)
{
	specialty = spec;
}

void Doctor::setIsAvailable(bool ava)
{
	isAvailable = ava;
}

void Doctor::setPatientsHandled(int pati)
{
	patientsHandled = pati;
}

Doctor::~Doctor()
{
}
