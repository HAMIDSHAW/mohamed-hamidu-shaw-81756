#include "Patient.h"

Patient::Patient()
    : patientID(""), name(""), age(0), gender(""), contact("") {}

Patient::Patient(string id, string name, int age, string gender, string contact)
    : patientID(id), name(name), age(age), gender(gender), contact(contact) {}

string Patient::getPatientID() const { return patientID; }
string Patient::getName()      const { return name; }
int    Patient::getAge()       const { return age; }
string Patient::getGender()    const { return gender; }
string Patient::getContact()   const { return contact; }

void Patient::display() const
{
    cout << "  Patient ID : " << patientID << "\n"
         << "  Name       : " << name      << "\n"
         << "  Age        : " << age       << "\n"
         << "  Gender     : " << gender    << "\n"
         << "  Contact    : " << contact   << "\n";
}
