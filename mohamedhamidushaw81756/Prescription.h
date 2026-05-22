#ifndef PRESCRIPTION_H
#define PRESCRIPTION_H

#include <iostream>
using namespace std;

class Prescription
{
    public:
        Prescription();
        Prescription(string medicine, string dosage, string duration);
        string getMedicine() const;
        string getDosage()   const;
        string getDuration() const;
        void display() const;

    protected:

    private:
        string medicine;
        string dosage;
        string duration;
};

#endif // PRESCRIPTION_H
