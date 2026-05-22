#include "Prescription.h"

Prescription::Prescription()
    : medicine(""), dosage(""), duration("") {}

Prescription::Prescription(string medicine, string dosage, string duration)
    : medicine(medicine), dosage(dosage), duration(duration) {}

string Prescription::getMedicine() const { return medicine; }
string Prescription::getDosage()   const { return dosage; }
string Prescription::getDuration() const { return duration; }

void Prescription::display() const
{
    cout << "  Medicine : " << medicine << "\n"
         << "  Dosage   : " << dosage   << "\n"
         << "  Duration : " << duration << "\n";
}
