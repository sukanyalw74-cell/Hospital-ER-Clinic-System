#ifndef DOCTOR_H
#define DOCTOR_H

#include <string>

class Doctor
{
private:
	int id;
	std::string name;
	std::string gender;
	std::string specialty;
	bool isAvailable;
	int patientsHandled;
public:
	Doctor();
	Doctor(int id, std::string name,
		std::string gender,
		std::string specialty,
		bool isAvailable,
		int patientsHandled);
	//geter
	int getId() const;
	std::string getName() const;
	std::string getGender() const;
	std::string getSpecialty() const;
	bool getIsAvailable() const;
	int getPatientsHandled()const;
	//seter
	void setSpecialty(std::string spec);
	void setIsAvailable(bool ava);
	void setPatientsHandled(int pati);

	~Doctor();
};

#endif 
