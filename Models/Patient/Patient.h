#ifndef PATIENT_H
#define PATIENT_H
#include <string>

class Patient
{
private:
	int id;
	std::string name;
	int age;
	std::string gender;
	int severityLevel;
	std::string diagnosis;
	std::string status;
	int assignedDoctorId;
public:
	Patient()
	{
		id = 0;
		name = "";
		age = 0;
		gender = "";
		severityLevel = 0;
		diagnosis = "";
		status = "";
		assignedDoctorId = -1;
	}
	Patient(int id, std::string name, int age, std::string gender, int severityLevel,
		std::string diagnosis, std::string status, int assignedDoctorId)
	{
		this->id = id;
		this->name = name;
		this->age = age;
		this->gender = gender;
		this->severityLevel = severityLevel;
		this->diagnosis = diagnosis;
		this->status = status;
		this->assignedDoctorId = assignedDoctorId;
	}
	//geter
	int getId() const;
	std::string getName() const;
	int getAge() const;
	std::string getGender() const;
	int getSeverityLevel() const;
	std::string getDiagnosis() const;
	std::string getStatus() const;
	int getAssignedDoctorId() const;
	//seter
	void setSeverityLevel(int level);
	void setDiagnosis(std::string diag);
	void setStatus(std::string stat);
	void setAssignedDoctorId(int assig);
	//operator
	bool operator>(const Patient& other);
	bool operator<(const Patient& other);
	bool operator==(const Patient& other);
	~Patient();
};

#endif