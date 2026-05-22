#include "Doctor.h"

Doctor::Doctor()
    : doctorID(""), name(""), specialization("") {}

Doctor::Doctor(string id, string name, string specialization)
    : doctorID(id), name(name), specialization(specialization) {}

string Doctor::getDoctorID()       const { return doctorID; }
string Doctor::getName()           const { return name; }
string Doctor::getSpecialization() const { return specialization; }

void Doctor::display() const
{
    cout << "  Doctor ID      : " << doctorID       << "\n"
         << "  Name           : " << name           << "\n"
         << "  Specialization : " << specialization << "\n";
}
