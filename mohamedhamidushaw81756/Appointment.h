#ifndef APPOINTMENT_H
#define APPOINTMENT_H

#include <iostream>
#include "Patient.h"
#include "Doctor.h"
#include "Prescription.h"
using namespace std;

class Appointment
{
    public:
        Appointment();
        Appointment(string apptID, Patient patient, Doctor doctor, string date, string time);
        string getAppointmentID() const;
        string getDate()          const;
        string getTime()          const;
        Patient getPatient()      const;
        Doctor  getDoctor()       const;
        void addPrescription(Prescription p);
        void printRecord()        const;

    protected:

    private:
        string appointmentID;
        Patient patient;
        Doctor  doctor;
        string date;
        string time;
        Prescription prescription;
        bool hasPrescription;
};

#endif // APPOINTMENT_H
