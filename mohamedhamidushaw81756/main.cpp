#include <iostream>
#include <string>
#include <limits>
#include <iomanip>
#include "Patient.h"
#include "Doctor.h"
#include "Appointment.h"
#include "Prescription.h"
#include "OutpatientService.h"

using namespace std;

// ── helpers ──────────────────────────────────────────────────────────────────
void clearInput()
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void pressEnter()
{
    cout << "\n  Press ENTER to continue...";
    clearInput();
    cin.get();
}

void printLine()
{
    cout << "  --------------------------------------------------\n";
}

void printHeader(string title)
{
    cout << "\n";
    printLine();
    cout << "    " << title << "\n";
    printLine();
}

// ── ID generators ─────────────────────────────────────────────────────────────
string generatePatientID(int count)  { return "P-"   + to_string(1000 + count + 1); }
string generateDoctorID(int count)   { return "D-"   + to_string(200  + count + 1); }
string generateApptID(int count)     { return "APT-" + to_string(count + 1); }

// ── sub-menus ─────────────────────────────────────────────────────────────────

void registerPatient(OutpatientService &hospital)
{
    string name, gender, contact;
    int age;

    printHeader("REGISTER NEW PATIENT");
    clearInput();

    cout << "  Full Name      : "; getline(cin, name);
    cout << "  Age            : "; cin >> age; clearInput();
    cout << "  Gender         : "; getline(cin, gender);
    cout << "  Contact Number : "; getline(cin, contact);

    string id = generatePatientID(hospital.getPatientCount());
    Patient p(id, name, age, gender, contact);
    hospital.registerPatient(p);

    printLine();
    cout << "  Patient registered successfully!\n";
    cout << "  Patient ID     : " << id << "\n";
    cout << "  (Use this ID to book appointments)\n";
    printLine();
    pressEnter();
}

void addDoctor(OutpatientService &hospital)
{
    string name, spec;

    printHeader("ADD NEW DOCTOR");
    clearInput();

    cout << "  Full Name        : "; getline(cin, name);
    cout << "  Specialization   : "; getline(cin, spec);

    string id = generateDoctorID(hospital.getDoctorCount());
    Doctor d(id, name, spec);
    hospital.addDoctor(d);

    printLine();
    cout << "  Doctor added successfully!\n";
    cout << "  Doctor ID        : " << id << "\n";
    cout << "  (Use this ID when booking appointments)\n";
    printLine();
    pressEnter();
}

void bookAppointment(OutpatientService &hospital)
{
    string patientID, doctorID, date, apptTime;

    printHeader("BOOK APPOINTMENT");

    // Show patients first
    hospital.listAllPatients();
    if (hospital.getPatientCount() == 0) { pressEnter(); return; }

    cout << "  Enter Patient ID : "; cin >> patientID;
    Patient* p = hospital.findPatient(patientID);
    if (p == nullptr)
    {
        cout << "\n  ERROR: Patient ID not found. Please check and try again.\n";
        pressEnter(); return;
    }
    cout << "  Selected: " << p->getName() << "\n\n";

    // Show doctors
    hospital.listAllDoctors();
    if (hospital.getDoctorCount() == 0) { pressEnter(); return; }

    cout << "  Enter Doctor ID  : "; cin >> doctorID;
    Doctor* d = hospital.findDoctor(doctorID);
    if (d == nullptr)
    {
        cout << "\n  ERROR: Doctor ID not found. Please check and try again.\n";
        pressEnter(); return;
    }
    cout << "  Selected: " << d->getName() << " (" << d->getSpecialization() << ")\n\n";

    clearInput();
    cout << "  Appointment Date (e.g. 2026-06-01) : "; getline(cin, date);
    cout << "  Appointment Time (e.g. 09:00 AM)   : "; getline(cin, apptTime);

    string id = generateApptID(hospital.getAppointmentCount());
    Appointment appt(id, *p, *d, date, apptTime);
    hospital.bookAppointment(appt);

    printLine();
    cout << "  Appointment booked successfully!\n\n";
    cout << "  Appointment ID  : " << id         << "\n";
    cout << "  Patient         : " << p->getName()            << "\n";
    cout << "  Doctor          : " << d->getName()            << "\n";
    cout << "  Date            : " << date                    << "\n";
    cout << "  Time            : " << apptTime                << "\n";
    cout << "\n  NOTE: Save your Appointment ID (" << id << ") to issue a prescription later.\n";
    printLine();
    pressEnter();
}

void issuePrescription(OutpatientService &hospital)
{
    string apptID, medicine, dosage, duration;

    printHeader("ISSUE PRESCRIPTION");

    cout << "  Enter Appointment ID : "; cin >> apptID;
    clearInput();

    Appointment* appt = hospital.findAppointment(apptID);
    if (appt == nullptr)
    {
        cout << "\n  ERROR: Appointment ID not found. Use option 7 to view all appointments.\n";
        pressEnter(); return;
    }

    cout << "\n  Appointment found: " << appt->getPatient().getName()
         << " with " << appt->getDoctor().getName() << "\n\n";

    cout << "  Medicine Name  : "; getline(cin, medicine);
    cout << "  Dosage         : "; getline(cin, dosage);
    cout << "  Duration       : "; getline(cin, duration);

    Prescription rx(medicine, dosage, duration);
    hospital.issuePrescription(apptID, rx);

    printLine();
    cout << "  Prescription issued successfully!\n";
    printLine();
    pressEnter();
}

void searchAppointment(OutpatientService &hospital)
{
    string apptID;
    printHeader("SEARCH APPOINTMENT BY ID");
    cout << "  Enter Appointment ID (e.g. APT-1) : "; cin >> apptID;

    Appointment* appt = hospital.findAppointment(apptID);
    if (appt != nullptr)
        appt->printRecord();
    else
    {
        cout << "\n  ERROR: No appointment found with ID \"" << apptID << "\".\n";
        cout << "  Tip: Use option 7 to view all appointments and their IDs.\n";
    }
    pressEnter();
}

void searchPatient(OutpatientService &hospital)
{
    string patientID;
    printHeader("SEARCH PATIENT BY ID");
    cout << "  Enter Patient ID (e.g. P-1001) : "; cin >> patientID;

    Patient* p = hospital.findPatient(patientID);
    if (p != nullptr)
    {
        printLine();
        p->display();
        printLine();
    }
    else
    {
        cout << "\n  ERROR: No patient found with ID \"" << patientID << "\".\n";
        cout << "  Tip: Use option 5 to view all registered patients.\n";
    }
    pressEnter();
}

// ── main menu ─────────────────────────────────────────────────────────────────

void showMenu(OutpatientService &hospital)
{
    cout << "\n\n";
    cout << "  ==================================================\n";
    cout << "        CHOITHRAMS HOSPITAL - FREETOWN\n";
    cout << "        Outpatient Management System\n";
    cout << "  ==================================================\n";
    cout << "   Patients: " << hospital.getPatientCount()
         << "   |   Doctors: " << hospital.getDoctorCount()
         << "   |   Appointments: " << hospital.getAppointmentCount() << "\n";
    cout << "  --------------------------------------------------\n";
    cout << "   [1]  Register New Patient\n";
    cout << "   [2]  Add New Doctor\n";
    cout << "   [3]  Book Appointment\n";
    cout << "   [4]  Issue Prescription\n";
    cout << "   [5]  View All Patients\n";
    cout << "   [6]  View All Doctors\n";
    cout << "   [7]  View All Appointments\n";
    cout << "   [8]  Search Appointment by ID\n";
    cout << "   [9]  Search Patient by ID\n";
    cout << "   [0]  Exit\n";
    cout << "  --------------------------------------------------\n";
    cout << "   Your choice: ";
}

int main()
{
    OutpatientService hospital;
    int choice;

    cout << "\n  Welcome to Choithrams Hospital Outpatient System\n";

    do
    {
        showMenu(hospital);
        cin >> choice;

        switch (choice)
        {
            case 1:  registerPatient(hospital);        break;
            case 2:  addDoctor(hospital);              break;
            case 3:  bookAppointment(hospital);        break;
            case 4:  issuePrescription(hospital);      break;
            case 5:  hospital.listAllPatients();  pressEnter(); break;
            case 6:  hospital.listAllDoctors();   pressEnter(); break;
            case 7:  hospital.listAllAppointments(); pressEnter(); break;
            case 8:  searchAppointment(hospital);      break;
            case 9:  searchPatient(hospital);          break;
            case 0:
                cout << "\n  Thank you for using Choithrams Hospital System.\n";
                cout << "  Goodbye!\n\n";
                break;
            default:
                cout << "\n  Invalid option. Please enter a number from 0 to 9.\n";
                clearInput();
        }

    } while (choice != 0);

    return 0;
}
