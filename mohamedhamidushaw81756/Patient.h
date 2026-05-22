#ifndef PATIENT_H
#define PATIENT_H

#include <iostream>
using namespace std;

class Patient
{
    public:
        Patient();
        Patient(string id, string name, int age, string gender, string contact);
        string getPatientID() const;
        string getName() const;
        int getAge() const;
        string getGender() const;
        string getContact() const;
        void display() const;

    protected:

    private:
        string patientID;
        string name;
        int age;
        string gender;
        string contact;
};

#endif // PATIENT_H
