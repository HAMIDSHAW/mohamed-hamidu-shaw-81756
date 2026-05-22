#ifndef DOCTOR_H
#define DOCTOR_H

#include <iostream>
using namespace std;

class Doctor
{
    public:
        Doctor();
        Doctor(string id, string name, string specialization);
        string getDoctorID() const;
        string getName() const;
        string getSpecialization() const;
        void display() const;

    protected:

    private:
        string doctorID;
        string name;
        string specialization;
};

#endif // DOCTOR_H
