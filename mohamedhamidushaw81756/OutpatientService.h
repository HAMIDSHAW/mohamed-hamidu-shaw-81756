#ifndef OUTPATIENTSERVICE_H
#define OUTPATIENTSERVICE_H

#include <vector>
#include <iostream>
#include "Patient.h"
#include "Doctor.h"
#include "Appointment.h"
using namespace std;

class OutpatientService
{
    public:
        OutpatientService();
        void registerPatient(Patient patient);
        void addDoctor(Doctor doctor);
        void bookAppointment(Appointment appointment);
        void issuePrescription(string apptID, Prescription p);
        void listAllPatients()     const;
        void listAllDoctors()      const;
        void listAllAppointments() const;
        Patient*     findPatient(string patientID);
        Doctor*      findDoctor(string doctorID);
        Appointment* findAppointment(string apptID);
        int getPatientCount()     const;
        int getDoctorCount()      const;
        int getAppointmentCount() const;

    protected:

    private:
        vector<Patient>     patients;
        vector<Doctor>      doctors;
        vector<Appointment> appointments;
};

#endif // OUTPATIENTSERVICE_H
