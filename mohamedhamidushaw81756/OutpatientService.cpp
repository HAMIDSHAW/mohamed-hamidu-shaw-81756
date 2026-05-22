#include "OutpatientService.h"

OutpatientService::OutpatientService() {}

void OutpatientService::registerPatient(Patient patient)
{
    patients.push_back(patient);
}

void OutpatientService::addDoctor(Doctor doctor)
{
    doctors.push_back(doctor);
}

void OutpatientService::bookAppointment(Appointment appointment)
{
    appointments.push_back(appointment);
}

void OutpatientService::issuePrescription(string apptID, Prescription p)
{
    Appointment* appt = findAppointment(apptID);
    if (appt != nullptr)
        appt->addPrescription(p);
    else
        cout << "  ERROR: Appointment not found.\n";
}

void OutpatientService::listAllPatients() const
{
    cout << "\n  ==================================================\n";
    cout << "    REGISTERED PATIENTS (" << patients.size() << " total)\n";
    cout << "  ==================================================\n";
    if (patients.empty())
    {
        cout << "  No patients registered yet.\n";
        return;
    }
    for (int i = 0; i < (int)patients.size(); i++)
    {
        cout << "\n  Patient #" << (i + 1) << ":\n";
        patients[i].display();
        cout << "  --------------------------------------------------\n";
    }
}

void OutpatientService::listAllDoctors() const
{
    cout << "\n  ==================================================\n";
    cout << "    AVAILABLE DOCTORS (" << doctors.size() << " total)\n";
    cout << "  ==================================================\n";
    if (doctors.empty())
    {
        cout << "  No doctors added yet.\n";
        return;
    }
    for (int i = 0; i < (int)doctors.size(); i++)
    {
        cout << "\n  Doctor #" << (i + 1) << ":\n";
        doctors[i].display();
        cout << "  --------------------------------------------------\n";
    }
}

void OutpatientService::listAllAppointments() const
{
    cout << "\n  ==================================================\n";
    cout << "    ALL APPOINTMENTS (" << appointments.size() << " total)\n";
    cout << "  ==================================================\n";
    if (appointments.empty())
    {
        cout << "  No appointments booked yet.\n";
        return;
    }
    for (int i = 0; i < (int)appointments.size(); i++)
        appointments[i].printRecord();
}

Patient* OutpatientService::findPatient(string patientID)
{
    for (int i = 0; i < (int)patients.size(); i++)
        if (patients[i].getPatientID() == patientID)
            return &patients[i];
    return nullptr;
}

Doctor* OutpatientService::findDoctor(string doctorID)
{
    for (int i = 0; i < (int)doctors.size(); i++)
        if (doctors[i].getDoctorID() == doctorID)
            return &doctors[i];
    return nullptr;
}

Appointment* OutpatientService::findAppointment(string apptID)
{
    for (int i = 0; i < (int)appointments.size(); i++)
        if (appointments[i].getAppointmentID() == apptID)
            return &appointments[i];
    return nullptr;
}

int OutpatientService::getPatientCount()     const { return (int)patients.size(); }
int OutpatientService::getDoctorCount()      const { return (int)doctors.size(); }
int OutpatientService::getAppointmentCount() const { return (int)appointments.size(); }
