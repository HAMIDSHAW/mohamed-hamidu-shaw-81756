#include "Appointment.h"

Appointment::Appointment()
    : appointmentID(""), patient(), doctor(), date(""), time(""),
      prescription(), hasPrescription(false) {}

Appointment::Appointment(string apptID, Patient patient, Doctor doctor, string date, string time)
    : appointmentID(apptID), patient(patient), doctor(doctor),
      date(date), time(time), prescription(), hasPrescription(false) {}

string  Appointment::getAppointmentID() const { return appointmentID; }
string  Appointment::getDate()          const { return date; }
string  Appointment::getTime()          const { return time; }
Patient Appointment::getPatient()       const { return patient; }
Doctor  Appointment::getDoctor()        const { return doctor; }

void Appointment::addPrescription(Prescription p)
{
    prescription = p;
    hasPrescription = true;
}

void Appointment::printRecord() const
{
    cout << "\n  ==================================================\n";
    cout << "    OUTPATIENT APPOINTMENT RECORD\n";
    cout << "  ==================================================\n";
    cout << "  Appointment ID  : " << appointmentID << "\n";
    cout << "  Date            : " << date           << "\n";
    cout << "  Time            : " << time           << "\n";
    cout << "  --------------------------------------------------\n";
    cout << "  PATIENT DETAILS\n";
    cout << "  --------------------------------------------------\n";
    patient.display();
    cout << "  --------------------------------------------------\n";
    cout << "  ATTENDING DOCTOR\n";
    cout << "  --------------------------------------------------\n";
    doctor.display();
    cout << "  --------------------------------------------------\n";
    cout << "  PRESCRIPTION\n";
    cout << "  --------------------------------------------------\n";
    if (hasPrescription)
        prescription.display();
    else
        cout << "  Status : No prescription issued yet.\n";
    cout << "  ==================================================\n";
}
