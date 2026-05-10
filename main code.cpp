#pragma once

#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif

#include <iostream>
#include <cstring>
#include <fstream>
#include <sstream>
#include <ctime>

using namespace std;




class HospitalException
{
protected:

    char message[200];

public:

    HospitalException(const char* m)
    {
        strcpy(message, m);
    }

    virtual const char* what() const
    {
        return message;
    }

    virtual ~HospitalException()
    {
    }
};


class InsufficientFundsException : public HospitalException
{
public:

    InsufficientFundsException()
        : HospitalException("Error: Insufficient balance. Please top up your account!")
    {
    }
};


class SlotUnavailableException : public HospitalException
{
public:

    SlotUnavailableException()
        : HospitalException("Error: That time slot is already booked. Choose another!")
    {
    }
};



class InvalidInputException : public HospitalException
{
public:

    InvalidInputException(const char* m)
        : HospitalException(m)
    {
    }
};

class Person
{
protected:

    int   id;
    char* name;
    char* contact;
    char* password;

public:

   
    Person()
        : id(0)
    {
        name = new char[60]();
        contact = new char[15]();
        password = new char[30]();
    }

    
    Person(const Person& o)
        : id(o.id)
    {
        name = new char[60]();
        contact = new char[15]();
        password = new char[30]();

        strcpy(name, o.name);
        strcpy(contact, o.contact);
        strcpy(password, o.password);
    }

    
    Person& operator=(const Person& o)
    {
        if (this != &o)
        {
            id = o.id;
            strcpy(name, o.name);
            strcpy(contact, o.contact);
            strcpy(password, o.password);
        }
        return *this;
    }

   
    virtual ~Person()
    {
        delete[] name;
        delete[] contact;
        delete[] password;
    }

    

    void setId(int i)
    {
        id = i;
    }

    void setName(const char* n)
    {
        strcpy(name, n);
    }

    void setContact(const char* c)
    {
        strcpy(contact, c);
    }

    void setPassword(const char* p)
    {
        strcpy(password, p);
    }

    

    int getId() const
    {
        return id;
    }

    const char* getName() const
    {
        return name;
    }

    const char* getContact() const
    {
        return contact;
    }

    const char* getPassword() const
    {
        return password;
    }

    virtual void        display() const = 0;
    virtual const char* role()    const = 0;
};




class Patient : public Person
{
    int   age;
    char* gender;
    float balance;

public:

  
    Patient()
        : age(0), balance(0.0f)
    {
        gender = new char[5]();
    }

  
    Patient(const Patient& o)
        : Person(o), age(o.age), balance(o.balance)
    {
        gender = new char[5]();
        strcpy(gender, o.gender);
    }

  
    Patient& operator=(const Patient& o)
    {
        if (this != &o)
        {
            Person::operator=(o);
            age = o.age;
            balance = o.balance;
            strcpy(gender, o.gender);
        }
        return *this;
    }

   
    ~Patient()
    {
        delete[] gender;
    }

    

    void setAge(int a)
    {
        age = a;
    }

    void setGender(const char* g)
    {
        strcpy(gender, g);
    }

    void setBalance(float b)
    {
        balance = b;
    }

    

    int getAge() const
    {
        return age;
    }

    const char* getGender() const
    {
        return gender;
    }

    float getBalance() const
    {
        return balance;
    }

    Patient& operator+=(float amt)
    {
        balance += amt;
        return *this;
    }

    Patient& operator-=(float amt)
    {
        balance -= amt;
        return *this;
    }

    bool operator==(const Patient& o) const
    {
        return id == o.id;
    }

    friend ostream& operator<<(ostream& os, const Patient& p)
    {
        os << "Patient ID: " << p.id
            << " | Name: " << p.name
            << " | Age: " << p.age
            << " | Gender: " << p.gender
            << " | Contact: " << p.contact
            << " | Balance: PKR " << p.balance;
        return os;
    }

    

    void display() const override
    {
        cout << *this << endl;
    }

    const char* role() const override
    {
        return "Patient";
    }


    void setData(int i, const char* n, int a, const char* g,
        const char* c, const char* p, float b)
    {
        id = i;
        strcpy(name, n);
        age = a;
        strcpy(gender, g);
        strcpy(contact, c);
        strcpy(password, p);
        balance = b;
    }
};

class Doctor : public Person
{
    char* spec;
    float fee;

public:

    
    Doctor()
        : fee(0.0f)
    {
        spec = new char[60]();
    }

    
    Doctor(const Doctor& o)
        : Person(o), fee(o.fee)
    {
        spec = new char[60]();
        strcpy(spec, o.spec);
    }

    Doctor& operator=(const Doctor& o)
    {
        if (this != &o)
        {
            Person::operator=(o);
            fee = o.fee;
            strcpy(spec, o.spec);
        }
        return *this;
    }

    ~Doctor()
    {
        delete[] spec;
    }

    void setSpec(const char* s)
    {
        strcpy(spec, s);
    }

    void setFee(float f)
    {
        fee = f;
    }

    const char* getSpec() const
    {
        return spec;
    }

    float getFee() const
    {
        return fee;
    }


    bool operator==(const Doctor& o) const
    {
        return id == o.id;
    }

    friend ostream& operator<<(ostream& os, const Doctor& d)
    {
        os << "Doctor ID: " << d.id
            << " | Name: Dr. " << d.name
            << " | Specialization: " << d.spec
            << " | Contact: " << d.contact
            << " | Fee: PKR " << d.fee;
        return os;
    }


    void display() const override
    {
        cout << *this << endl;
    }

    const char* role() const override
    {
        return "Doctor";
    }

    void setData(int i, const char* n, const char* s,
        const char* c, const char* p, float f)
    {
        id = i;
        strcpy(name, n);
        strcpy(spec, s);
        strcpy(contact, c);
        strcpy(password, p);
        fee = f;
    }
};



class Admin : public Person
{
public:

    Admin()
    {
    }

    void display() const override
    {
        cout << "Admin | ID: " << id << " | Name: " << name << endl;
    }

    const char* role() const override
    {
        return "Admin";
    }

    void setData(int i, const char* n, const char* p)
    {
        id = i;
        strcpy(name, n);
        strcpy(password, p);
    }
};


class Appointment
{
    int   id;
    int   patientId;
    int   doctorId;
    char* date;
    char* slot;
    char* status;

public:

    Appointment()
        : id(0), patientId(0), doctorId(0)
    {
        date = new char[12]();
        slot = new char[10]();
        status = new char[12]();
        strcpy(status, "pending");
    }

    Appointment(const Appointment& o)
        : id(o.id), patientId(o.patientId), doctorId(o.doctorId)
    {
        date = new char[12]();
        slot = new char[10]();
        status = new char[12]();

        strcpy(date, o.date);
        strcpy(slot, o.slot);
        strcpy(status, o.status);
    }


    Appointment& operator=(const Appointment& o)
    {
        if (this != &o)
        {
           id = o.id;
          patientId = o.patientId;
         doctorId = o.doctorId;

            strcpy(date, o.date);
            strcpy(slot, o.slot);
            strcpy(status, o.status);
        }
        return *this;
    }

    ~Appointment()
    {
        delete[] date;
        delete[] slot;
        delete[] status;
    }

    void setId(int i)
    {
        id = i;
    }

    void setPatientId(int i)
    {
        patientId = i;
    }

    void setDoctorId(int i)
    {
        doctorId = i;
    }

    void setDate(const char* d)
    {
        strcpy(date, d);
    }

    void setSlot(const char* s)
    {
        strcpy(slot, s);
    }

    void setStatus(const char* s)
    {
        strcpy(status, s);
    }


    int getId() const
    {
        return id;
    }

    int getPatientId() const
    {
        return patientId;
    }

    int getDoctorId() const
    {
        return doctorId;
    }

    const char* getDate() const
    {
        return date;
    }

    const char* getSlot() const
    {
        return slot;
    }

    const char* getStatus() const
    {
        return status;
    }

    bool operator==(const Appointment& o) const
    {
        return doctorId == o.doctorId
            && strcmp(date, o.date) == 0
            && strcmp(slot, o.slot) == 0
            && strcmp(status, "cancelled") != 0
            && strcmp(o.status, "cancelled") != 0;
    }

    friend ostream& operator<<(ostream& os, const Appointment& a)
    {
        os << "Appt ID: " << a.id
            << " | Patient ID: " << a.patientId
            << " | Doctor ID: " << a.doctorId
            << " | Date: " << a.date
            << " | Slot: " << a.slot
            << " | Status: " << a.status;
        return os;
    }
};

class Bill
{
    int   id;
    int   patientId;
    int   apptId;
    float amount;
    char* status;
    char* date;

public:

    Bill()
        : id(0), patientId(0), apptId(0), amount(0.0f)
    {
        status = new char[12]();
        date = new char[12]();
        strcpy(status, "unpaid");
    }

    Bill(const Bill& o)
        : id(o.id), patientId(o.patientId), apptId(o.apptId), amount(o.amount)
    {
        status = new char[12]();
        date = new char[12]();

        strcpy(status, o.status);
        strcpy(date, o.date);
    }

    Bill& operator=(const Bill& o)
    {
        if (this != &o)
        {
            id = o.id;
            patientId = o.patientId;
            apptId = o.apptId;
            amount = o.amount;

            strcpy(status, o.status);
            strcpy(date, o.date);
        }
        return *this;
    }

    ~Bill()
    {
        delete[] status;
        delete[] date;
    }

    void setId(int i)
    {
        id = i;
    }

    void setPatientId(int i)
    {
        patientId = i;
    }

    void setApptId(int i)
    {
        apptId = i;
    }

    void setAmount(float f)
    {
        amount = f;
    }

    void setStatus(const char* s)
    {
        strcpy(status, s);
    }

    void setDate(const char* d)
    {
        strcpy(date, d);
    }

    int getId() const
    {
        return id;
    }

    int getPatientId() const
    {
        return patientId;
    }

    int getApptId() const
    {
        return apptId;
    }

    float getAmount() const
    {
        return amount;
    }

    const char* getStatus() const
    {
        return status;
    }

    const char* getDate() const
    {
        return date;
    }
};

class Prescription
{
    int   id;
    int   apptId;
    int   patientId;
    int   doctorId;
    char* date;
    char* medicines;
    char* notes;

public:

   
    Prescription()
        : id(0), apptId(0), patientId(0), doctorId(0)
    {
        date = new char[12]();
        medicines = new char[510]();
        notes = new char[310]();
    }

    Prescription(const Prescription& o)
        : id(o.id), apptId(o.apptId), patientId(o.patientId), doctorId(o.doctorId)
    {
        date = new char[12]();
        medicines = new char[510]();
        notes = new char[310]();

        strcpy(date, o.date);
        strcpy(medicines, o.medicines);
        strcpy(notes, o.notes);
    }

   
    Prescription& operator=(const Prescription& o)
    {
        if (this != &o)
        {
            id = o.id;
            apptId = o.apptId;
            patientId = o.patientId;
            doctorId = o.doctorId;

            strcpy(date, o.date);
            strcpy(medicines, o.medicines);
            strcpy(notes, o.notes);
        }
        return *this;
    }

    // Destructor
    ~Prescription()
    {
        delete[] date;
        delete[] medicines;
        delete[] notes;
    }

    // ----- Setters -----

    void setId(int i)
    {
        id = i;
    }

    void setApptId(int i)
    {
        apptId = i;
    }

    void setPatientId(int i)
    {
        patientId = i;
    }

    void setDoctorId(int i)
    {
        doctorId = i;
    }

    void setDate(const char* d)
    {
        strcpy(date, d);
    }

    void setMedicines(const char* m)
    {
        strcpy(medicines, m);
    }

    void setNotes(const char* n)
    {
        strcpy(notes, n);
    }

    // ----- Getters -----

    int getId() const
    {
        return id;
    }

    int getApptId() const
    {
        return apptId;
    }

    int getPatientId() const
    {
        return patientId;
    }

    int getDoctorId() const
    {
        return doctorId;
    }

    const char* getDate() const
    {
        return date;
    }

    const char* getMedicines() const
    {
        return medicines;
    }

    const char* getNotes() const
    {
        return notes;
    }
};

template<typename T>
class Storage
{
    T* data;
    int count;
    int capacity;

public:

   
    Storage(int cap = 200)
        : count(0), capacity(cap)
    {
        data = new T[capacity];
    }

    
    ~Storage()
    {
        delete[] data;
    }

    // Add item to storage
    bool add(const T& item)
    {
        if (count >= capacity)
        {
            cout << "Storage is full!" << endl;
            return false;
        }
        data[count++] = item;
        return true;
    }

    bool removeById(int searchId)
    {
        for (int i = 0; i < count; i++)
        {
            if (data[i].getId() == searchId)
            {
                for (int j = i; j < count - 1; j++)
                {
                    data[j] = data[j + 1];
                }
                count--;
                return true;
            }
        }
        return false;
    }

   
    T* findById(int searchId)
    {
        for (int i = 0; i < count; i++)
        {
            if (data[i].getId() == searchId)
            {
                return &data[i];
            }
        }
        return nullptr;
    }

   
    T& operator[](int index)
    {
        return data[index];
    }

    int size() const
    {
        return count;
    }

    void clear()
    {
        count = 0;
    }
};

class Validator
{
public:

    static bool validateContact(const char* c)
    {
        if (strlen(c) != 11)
        {
            return false;
        }
        for (int i = 0; i < 11; i++)
        {
            if (!isdigit(c[i]))
            {
                return false;
            }
        }
        return true;
    }

    static bool validatePassword(const char* p)
    {
        return strlen(p) >= 6;
    }

    static bool validateDate(const char* d)
    {
        if (strlen(d) != 10)
        {
            return false;
        }
        if (d[2] != '-' || d[5] != '-')
        {
            return false;
        }

        char dayBuf[3] = { d[0], d[1], '\0' };
        char monBuf[3] = { d[3], d[4], '\0' };

        int day = atoi(dayBuf);
        int mon = atoi(monBuf);

        return (day >= 1 && day <= 31 && mon >= 1 && mon <= 12);
    }

    static bool validateTimeSlot(const char* slot)
    {
        const char* validSlots[] =
        {
            "09:00", "10:00", "11:00", "12:00",
            "13:00", "14:00", "15:00", "16:00"
        };

        for (int i = 0; i < 8; i++)
        {
            if (strcmp(slot, validSlots[i]) == 0)
            {
                return true;
            }
        }
        return false;
    }
};




class FileHandler
{
public:


    static void loadPatients(Storage<Patient>& s)
    {
        ifstream file("patients.txt");
        if (!file.is_open())
        {
            return;
        }

        char line[200];
        while (file.getline(line, 200))
        {
            if (line[0] == '\0')
            {
                continue;
            }

            char id[10], name[60], age[5], gender[5];
            char contact[15], pass[30], bal[15];

            sscanf(line, "%[^,],%[^,],%[^,],%[^,],%[^,],%[^,],%[^\n]",
                id, name, age, gender, contact, pass, bal);

            Patient p;
            p.setData(atoi(id), name, atoi(age), gender,
                contact, pass, (float)atof(bal));
            s.add(p);
        }

        file.close();
    }

    static void loadDoctors(Storage<Doctor>& s)
    {
        ifstream file("doctors.txt");
        if (!file.is_open())
        {
            return;
        }

        char line[200];
        while (file.getline(line, 200))
        {
            if (line[0] == '\0')
            {
                continue;
            }

            char id[10], name[60], spec[60];
            char contact[15], pass[30], fee[15];

            sscanf(line, "%[^,],%[^,],%[^,],%[^,],%[^,],%[^\n]",
                id, name, spec, contact, pass, fee);

            Doctor d;
            d.setData(atoi(id), name, spec, contact, pass, (float)atof(fee));
            s.add(d);
        }

        file.close();
    }

    static void loadAdmin(Admin& a)
    {
        ifstream file("admin.txt");
        if (!file.is_open())
        {
            return;
        }

        char line[100];
        if (file.getline(line, 100))
        {
            char id[10], name[60], pass[30];
            sscanf(line, "%[^,],%[^,],%[^\n]", id, name, pass);
            a.setData(atoi(id), name, pass);
        }

        file.close();
    }

    static void loadAppointments(Storage<Appointment>& s)
    {
        ifstream file("appointments.txt");
        if (!file.is_open())
        {
            return;
        }

        char line[150];
        while (file.getline(line, 150))
        {
            if (line[0] == '\0')
            {
                continue;
            }

            char id[10], pid[10], did[10];
            char date[12], slot[10], status[12];

            sscanf(line, "%[^,],%[^,],%[^,],%[^,],%[^,],%[^\n]",
                id, pid, did, date, slot, status);

            Appointment a;
            a.setId(atoi(id));
            a.setPatientId(atoi(pid));
            a.setDoctorId(atoi(did));
            a.setDate(date);
            a.setSlot(slot);
            a.setStatus(status);

            s.add(a);
        }

        file.close();
    }

    static void loadBills(Storage<Bill>& s)
    {
        ifstream file("bills.txt");
        if (!file.is_open())
        {
            return;
        }

        char line[150];
        while (file.getline(line, 150))
        {
            if (line[0] == '\0')
            {
                continue;
            }

            char id[10], pid[10], aid[10];
            char amt[15], status[12], date[12];

            sscanf(line, "%[^,],%[^,],%[^,],%[^,],%[^,],%[^\n]",
                id, pid, aid, amt, status, date);

            Bill b;
            b.setId(atoi(id));
            b.setPatientId(atoi(pid));
            b.setApptId(atoi(aid));
            b.setAmount((float)atof(amt));
            b.setStatus(status);
            b.setDate(date);

            s.add(b);
        }

        file.close();
    }

    static void loadPrescriptions(Storage<Prescription>& s)
    {
        ifstream file("prescriptions.txt");
        if (!file.is_open())
        {
            return;
        }

        char line[900];
        while (file.getline(line, 900))
        {
            if (line[0] == '\0')
            {
                continue;
            }

            char id[10], aid[10], pid[10], did[10];
            char date[12], meds[510], notes[310];

            sscanf(line, "%[^,],%[^,],%[^,],%[^,],%[^,],%[^,],%[^\n]",
                id, aid, pid, did, date, meds, notes);

            Prescription pr;
            pr.setId(atoi(id));
            pr.setApptId(atoi(aid));
            pr.setPatientId(atoi(pid));
            pr.setDoctorId(atoi(did));
            pr.setDate(date);
            pr.setMedicines(meds);
            pr.setNotes(notes);

            s.add(pr);
        }

        file.close();
    }
    static void savePatients(Storage<Patient>& s)
    {
        ofstream file("patients.txt");

        for (int i = 0; i < s.size(); i++)
        {
            file << s[i].getId() << ","
                << s[i].getName() << ","
                << s[i].getAge() << ","
                << s[i].getGender() << ","
                << s[i].getContact() << ","
                << s[i].getPassword() << ","
                << s[i].getBalance() << "\n";
        }

        file.close();
    }

    static void saveDoctors(Storage<Doctor>& s)
    {
        ofstream file("doctors.txt");

        for (int i = 0; i < s.size(); i++)
        {
            file << s[i].getId() << ","
                << s[i].getName() << ","
                << s[i].getSpec() << ","
                << s[i].getContact() << ","
                << s[i].getPassword() << ","
                << s[i].getFee() << "\n";
        }

        file.close();
    }

    static void saveAppointments(Storage<Appointment>& s)
    {
        ofstream file("appointments.txt");

        for (int i = 0; i < s.size(); i++)
        {
            file << s[i].getId() << ","
                << s[i].getPatientId() << ","
                << s[i].getDoctorId() << ","
                << s[i].getDate() << ","
                << s[i].getSlot() << ","
                << s[i].getStatus() << "\n";
        }

        file.close();
    }

    static void saveBills(Storage<Bill>& s)
    {
        ofstream file("bills.txt");

        for (int i = 0; i < s.size(); i++)
        {
            file << s[i].getId() << ","
                << s[i].getPatientId() << ","
                << s[i].getApptId() << ","
                << s[i].getAmount() << ","
                << s[i].getStatus() << ","
                << s[i].getDate() << "\n";
        }

        file.close();
    }

    static void savePrescriptions(Storage<Prescription>& s)
    {
        ofstream file("prescriptions.txt");

        for (int i = 0; i < s.size(); i++)
        {
            file << s[i].getId() << ","
                << s[i].getApptId() << ","
                << s[i].getPatientId() << ","
                << s[i].getDoctorId() << ","
                << s[i].getDate() << ","
                << s[i].getMedicines() << ","
                << s[i].getNotes() << "\n";
        }

        file.close();
    }

    static float calculateDailyRevenue(const char* targetDate)
    {
        ifstream file("bills.txt");
        float total = 0.0f;

        if (!file.is_open())
        {
            return total;
        }

        char line[150];
        while (file.getline(line, 150))
        {
            if (line[0] == '\0')
            {
                continue;
            }

            char id[10], pid[10], aid[10];
            char amt[15], status[12], date[12];

            sscanf(line, "%[^,],%[^,],%[^,],%[^,],%[^,],%[^\n]",
                id, pid, aid, amt, status, date);

            if (strcmp(date, targetDate) == 0 && strcmp(status, "paid") == 0)
            {
                total += (float)atof(amt);
            }
        }

        file.close();
        return total;
    }

    static void archivePatient(Patient& p)
    {
        ofstream file("discharged_patients.txt", ios::app);

        if (file.is_open())
        {
            file << "ID: " << p.getId()
                << " | Name: " << p.getName()
                << " | Discharged on: " << __DATE__ << "\n";
            file.close();
        }
    }

    static void logSecurityEvent(const char* role, int enteredId, const char* result)
    {
        ofstream file("security_log.txt", ios::app);

        if (file.is_open())
        {
            time_t now = time(0);
            char* dt = ctime(&now);

            if (dt[strlen(dt) - 1] == '\n')
            {
                dt[strlen(dt) - 1] = '\0';
            }

            file << "[" << dt << "] Role: " << role
                << " | ID: " << enteredId
                << " | " << result << "\n";

            file.close();
        }
    }
};



Storage<Patient>      gPatients;
Storage<Doctor>       gDoctors;
Storage<Appointment>  gAppointments;
Storage<Bill>         gBills;
Storage<Prescription> gPrescriptions;
Admin                 gAdmin;


int nextPatientId()
{
    return gPatients.size() + 101;
}

int nextDoctorId()
{
    return gDoctors.size() + 60;
}

int nextApptId()
{
    return gAppointments.size() + 1;
}

int nextBillId()
{
    return gBills.size() + 1;
}

int nextPrescId()
{
    return gPrescriptions.size() + 1;
}


void loadAll()
{
    FileHandler::loadPatients(gPatients);
    FileHandler::loadDoctors(gDoctors);
    FileHandler::loadAdmin(gAdmin);
    FileHandler::loadAppointments(gAppointments);
    FileHandler::loadBills(gBills);
    FileHandler::loadPrescriptions(gPrescriptions);

    if (gAdmin.getId() == 0)
    {
        gAdmin.setData(1, "Admin", "abdullah999");
    }
}

Patient* loginPatient()
{
    int  id;
    char pass[30];

    cout << "Enter Patient ID: ";
    cin >> id;

    cout << "Enter Password:   ";
    cin >> pass;

    Patient* p = gPatients.findById(id);

    if (p && strcmp(p->getPassword(), pass) == 0)
    {
        return p;
    }

    return nullptr;
}

Doctor* loginDoctor()
{
    int  id;
    char pass[30];

    cout << "Enter Doctor ID:  ";
    cin >> id;

    cout << "Enter Password:   ";
    cin >> pass;

    Doctor* d = gDoctors.findById(id);

    if (d && strcmp(d->getPassword(), pass) == 0)
    {
        return d;
    }

    return nullptr;
}

bool loginAdmin()
{
    int  id;
    char pass[30];

    cout << "Enter Admin ID:   ";
    cin >> id;

    cout << "Enter Password:   ";
    cin >> pass;

    return (gAdmin.getId() == id && strcmp(gAdmin.getPassword(), pass) == 0);
}
void registerPatient()
{
    int  id = nextPatientId();
    char name[60], gender[5], contact[15], pass[30];
    int  age;

    cout << "\n--- New Patient Registration ---" << endl;

    cout << "Full Name:               ";
    cin.ignore();
    cin.getline(name, 60);

    cout << "Age:                     ";
    cin >> age;

    cout << "Gender (M/F):            ";
    cin >> gender;

    cout << "Contact (11 digits):     ";
    cin >> contact;

    cout << "Create Password (min 6): ";
    cin >> pass;

    if (!Validator::validateContact(contact))
    {
        cout << "Registration failed: contact must be exactly 11 digits." << endl;
        return;
    }

    if (!Validator::validatePassword(pass))
    {
        cout << "Registration failed: password must be at least 6 characters." << endl;
        return;
    }

    Patient p;
    p.setData(id, name, age, gender, contact, pass, 0.0f);
    gPatients.add(p);
    FileHandler::savePatients(gPatients);

    cout << "Registration successful! Your Patient ID is: " << id << endl;
}



void bookAppointment(Patient* p)
{

    cout << "\n--- Available Doctors ---" << endl;

    for (int i = 0; i < gDoctors.size(); i++)
    {
        cout << gDoctors[i] << endl;
    }

    int docId;
    cout << "\nEnter Doctor ID: ";
    cin >> docId;

    Doctor* doc = gDoctors.findById(docId);

    if (!doc)
    {
        cout << "Doctor not found." << endl;
        return;
    }


    char date[15];
    bool dateOk = false;

    for (int attempt = 1; attempt <= 3; attempt++)
    {
        cout << "Enter appointment date (DD-MM-YYYY): ";
        cin >> date;

        if (Validator::validateDate(date))
        {
            dateOk = true;
            break;
        }

        cout << "Invalid date format. Attempt " << attempt << "/3" << endl;
    }

    if (!dateOk)
    {
        return;
    }

    const char* slots[] =
    {
        "09:00", "10:00", "11:00", "12:00",
        "13:00", "14:00", "15:00", "16:00"
    };

    cout << "\nAvailable slots for " << date << ": ";

    for (int i = 0; i < 8; i++)
    {
        bool taken = false;

        for (int j = 0; j < gAppointments.size(); j++)
        {
            if (gAppointments[j].getDoctorId() == docId
                && strcmp(gAppointments[j].getDate(), date) == 0
                && strcmp(gAppointments[j].getSlot(), slots[i]) == 0
                && strcmp(gAppointments[j].getStatus(), "cancelled") != 0)
            {
                taken = true;
                break;
            }
        }

        if (!taken)
        {
            cout << "[" << slots[i] << "] ";
        }
    }

    cout << endl;

    char selectedSlot[10];
    cout << "Enter time slot: ";
    cin >> selectedSlot;

    if (!Validator::validateTimeSlot(selectedSlot))
    {
        cout << "Invalid time slot." << endl;
        return;
    }


    for (int j = 0; j < gAppointments.size(); j++)
    {
        if (gAppointments[j].getDoctorId() == docId
            && strcmp(gAppointments[j].getDate(), date) == 0
            && strcmp(gAppointments[j].getSlot(), selectedSlot) == 0
            && strcmp(gAppointments[j].getStatus(), "cancelled") != 0)
        {
            try
            {
                throw SlotUnavailableException();
            }
            catch (HospitalException& e)
            {
                cout << e.what() << endl;
                return;
            }
        }
    }
    try
    {
        if (p->getBalance() < doc->getFee())
        {
            throw InsufficientFundsException();
        }
    }
    catch (HospitalException& e)
    {
        cout << e.what() << endl;
        return;
    }


    *p -= doc->getFee();

    Appointment a;
    a.setId(nextApptId());
    a.setPatientId(p->getId());
    a.setDoctorId(docId);
    a.setDate(date);
    a.setSlot(selectedSlot);
    a.setStatus("pending");
    gAppointments.add(a);

    Bill b;
    b.setId(nextBillId());
    b.setPatientId(p->getId());
    b.setApptId(a.getId());
    b.setAmount(doc->getFee());
    b.setStatus("unpaid");
    b.setDate(date);
    gBills.add(b);

    FileHandler::savePatients(gPatients);
    FileHandler::saveAppointments(gAppointments);
    FileHandler::saveBills(gBills);

    cout << "Appointment confirmed successfully! Appointment ID: " << a.getId() << endl;
}


void cancelAppointment(Patient* p)
{
    cout << "\n--- Your Pending Appointments ---" << endl;

    bool any = false;

    for (int i = 0; i < gAppointments.size(); i++)
    {
        if (gAppointments[i].getPatientId() == p->getId()
            && strcmp(gAppointments[i].getStatus(), "pending") == 0)
        {
            cout << gAppointments[i] << endl;
            any = true;
        }
    }

    if (!any)
    {
        cout << "You have no pending appointments to cancel." << endl;
        return;
    }

    int apptId;
    cout << "Enter Appointment ID to cancel: ";
    cin >> apptId;

    Appointment* a = gAppointments.findById(apptId);

    if (!a
        || a->getPatientId() != p->getId()
        || strcmp(a->getStatus(), "pending") != 0)
    {
        cout << "Invalid appointment ID." << endl;
        return;
    }

    Doctor* doc = gDoctors.findById(a->getDoctorId());
    float   fee = doc ? doc->getFee() : 0.0f;

    a->setStatus("cancelled");

    for (int i = 0; i < gBills.size(); i++)
    {
        if (gBills[i].getApptId() == apptId)
        {
            gBills[i].setStatus("cancelled");
        }
    }

    *p += fee;  

    FileHandler::savePatients(gPatients);
    FileHandler::saveAppointments(gAppointments);
    FileHandler::saveBills(gBills);

    cout << "Appointment #" << apptId
        << " cancelled. PKR " << fee
        << " refunded to your account." << endl;
}


void viewMyAppointments(Patient* p)
{
    cout << "\n--- Your Appointment History ---" << endl;

    bool found = false;

    for (int i = 0; i < gAppointments.size(); i++)
    {
        if (gAppointments[i].getPatientId() == p->getId())
        {
            Doctor* d = gDoctors.findById(gAppointments[i].getDoctorId());
            cout << gAppointments[i];

            if (d)
            {
                cout << " | Dr. " << d->getName()
                    << " (" << d->getSpec() << ")";
            }

            cout << endl;
            found = true;
        }
    }

    if (!found)
    {
        cout << "No appointments found on your record." << endl;
    }
}


void viewMedicalRecords(Patient* p)
{
    cout << "\n--- Your Medical Records ---" << endl;

    bool found = false;

    for (int i = 0; i < gPrescriptions.size(); i++)
    {
        if (gPrescriptions[i].getPatientId() == p->getId())
        {
            Doctor* d = gDoctors.findById(gPrescriptions[i].getDoctorId());

            cout << "Date: " << gPrescriptions[i].getDate()
                << " | Dr. " << (d ? d->getName() : "Unknown")
                << " | Medicines: " << gPrescriptions[i].getMedicines()
                << " | Notes: " << gPrescriptions[i].getNotes()
                << endl;

            found = true;
        }
    }

    if (!found)
    {
        cout << "No medical records found." << endl;
    }
}


void viewBills(Patient* p)
{
    cout << "\n--- Your Bills ---" << endl;

    bool  found = false;
    float outstanding = 0.0f;

    for (int i = 0; i < gBills.size(); i++)
    {
        if (gBills[i].getPatientId() == p->getId())
        {
            cout << "Bill ID: " << gBills[i].getId()
                << " | Appt ID: " << gBills[i].getApptId()
                << " | Amount: PKR " << gBills[i].getAmount()
                << " | Status: " << gBills[i].getStatus()
                << " | Date: " << gBills[i].getDate()
                << endl;

            if (strcmp(gBills[i].getStatus(), "unpaid") == 0)
            {
                outstanding += gBills[i].getAmount();
            }

            found = true;
        }
    }

    if (!found)
    {
        cout << "No bills found." << endl;
        return;
    }

    cout << "Total Outstanding: PKR " << outstanding << endl;
}


void payBill(Patient* p)
{
    cout << "\n--- Unpaid Bills ---" << endl;

    bool any = false;

    for (int i = 0; i < gBills.size(); i++)
    {
        if (gBills[i].getPatientId() == p->getId()
            && strcmp(gBills[i].getStatus(), "unpaid") == 0)
        {
            cout << "Bill ID: " << gBills[i].getId()
                << " | Amount: PKR " << gBills[i].getAmount()
                << " | Date: " << gBills[i].getDate()
                << endl;
            any = true;
        }
    }

    if (!any)
    {
        cout << "No unpaid bills found." << endl;
        return;
    }

    int billId;
    cout << "Enter Bill ID to pay: ";
    cin >> billId;

    Bill* b = gBills.findById(billId);

    if (!b
        || b->getPatientId() != p->getId()
        || strcmp(b->getStatus(), "unpaid") != 0)
    {
        cout << "Invalid Bill ID." << endl;
        return;
    }

    try
    {
        if (p->getBalance() < b->getAmount())
        {
            throw InsufficientFundsException();
        }
    }
    catch (HospitalException& e)
    {
        cout << e.what() << endl;
        return;
    }

    *p -= b->getAmount();
    b->setStatus("paid");

    FileHandler::savePatients(gPatients);
    FileHandler::saveBills(gBills);

    cout << "Payment successful! Remaining balance: PKR " << p->getBalance() << endl;
}


void topUpBalance(Patient* p)
{
    float amount;
    cout << "Enter amount to add (PKR): ";
    cin >> amount;

    if (amount <= 0)
    {
        cout << "Amount must be a positive value." << endl;
        return;
    }

    *p += amount;  // Overloaded +=

    FileHandler::savePatients(gPatients);
    cout << "Balance updated! New Balance: PKR " << p->getBalance() << endl;
}


void patientMenu(Patient* p)
{
    int choice;

    while (true)
    {
        cout << "\n=== Patient Panel: " << p->getName()
            << " | Balance: PKR " << p->getBalance() << " ===" << endl;
        cout << "1. Book Appointment" << endl;
        cout << "2. Cancel Appointment" << endl;
        cout << "3. My Appointments" << endl;
        cout << "4. Medical Records" << endl;
        cout << "5. View Bills" << endl;
        cout << "6. Pay Bill" << endl;
        cout << "7. Top Up Balance" << endl;
        cout << "8. Logout" << endl;
        cout << "Selection: ";
        cin >> choice;

        if (choice == 8) { cout << "Logging out..." << endl; break; }
        else if (choice == 1) bookAppointment(p);
        else if (choice == 2) cancelAppointment(p);
        else if (choice == 3) viewMyAppointments(p);
        else if (choice == 4) viewMedicalRecords(p);
        else if (choice == 5) viewBills(p);
        else if (choice == 6) payBill(p);
        else if (choice == 7) topUpBalance(p);
        else cout << "Invalid choice. Please select 1-8." << endl;
    }
}


void doctorMenu(Doctor* d)
{
    int  choice;
    char today[15] = "12-05-2026";  // Hardcoded today's date

    while (true)
    {
        cout << "\n=== Dr. " << d->getName()
            << " | " << d->getSpec() << " ===" << endl;
        cout << "1. Today's Appointments (" << today << ")" << endl;
        cout << "2. Mark Appointment as Completed" << endl;
        cout << "3. Mark Patient as No-Show" << endl;
        cout << "4. Write Prescription" << endl;
        cout << "5. Patient History" << endl;
        cout << "6. Logout" << endl;
        cout << "Selection: ";
        cin >> choice;

        if (choice == 6)
        {
            cout << "Logging out..." << endl;
            break;
        }

        if (choice == 1)
        {
            cout << "\n--- Schedule for " << today << " ---" << endl;

            bool found = false;

            for (int i = 0; i < gAppointments.size(); i++)
            {
                if (gAppointments[i].getDoctorId() == d->getId()
                    && strcmp(gAppointments[i].getDate(), today) == 0)
                {
                    Patient* p = gPatients.findById(gAppointments[i].getPatientId());
                    cout << gAppointments[i];

                    if (p)
                    {
                        cout << " | " << p->getName();
                    }

                    cout << endl;
                    found = true;
                }
            }

            if (!found)
            {
                cout << "No appointments scheduled for today." << endl;
            }
        }

      
        else if (choice == 2)
        {
            int apptId;
            cout << "Enter Appointment ID to mark complete: ";
            cin >> apptId;

            Appointment* a = gAppointments.findById(apptId);

            if (a
                && a->getDoctorId() == d->getId()
                && strcmp(a->getDate(), today) == 0
                && strcmp(a->getStatus(), "pending") == 0)
            {
                a->setStatus("completed");
                FileHandler::saveAppointments(gAppointments);
                cout << "Appointment #" << apptId << " marked as completed." << endl;
            }
            else
            {
                cout << "Error: Appointment must be yours, today's, and currently pending." << endl;
            }
        }

        
        else if (choice == 3)
        {
            int apptId;
            cout << "Enter Appointment ID to mark no-show: ";
            cin >> apptId;

            Appointment* a = gAppointments.findById(apptId);

            if (a
                && a->getDoctorId() == d->getId()
                && strcmp(a->getDate(), today) == 0
                && strcmp(a->getStatus(), "pending") == 0)
            {
                a->setStatus("noshow");

                for (int i = 0; i < gBills.size(); i++)
                {
                    if (gBills[i].getApptId() == apptId)
                    {
                        gBills[i].setStatus("cancelled");
                    }
                }

                FileHandler::saveAppointments(gAppointments);
                FileHandler::saveBills(gBills);
                cout << "Appointment #" << apptId << " marked as no-show." << endl;
            }
            else
            {
                cout << "Error: Appointment must be yours, today's, and currently pending." << endl;
            }
        }

       
        else if (choice == 4)
        {
            int apptId;
            cout << "Enter Appointment ID for prescription: ";
            cin >> apptId;

            Appointment* a = gAppointments.findById(apptId);

            if (!a
                || a->getDoctorId() != d->getId()
                || strcmp(a->getStatus(), "completed") != 0)
            {
                cout << "Error: Prescription can only be written for your completed appointments." << endl;
                continue;
            }

            bool exists = false;

            for (int i = 0; i < gPrescriptions.size(); i++)
            {
                if (gPrescriptions[i].getApptId() == apptId)
                {
                    exists = true;
                    break;
                }
            }

            if (exists)
            {
                cout << "Prescription already exists for this appointment." << endl;
                continue;
            }

            char meds[510], notes[310];

            cout << "Enter Medicines:       ";
            cin.ignore();
            cin.getline(meds, 500);

            cout << "Enter Special Notes:   ";
            cin.getline(notes, 300);

            Prescription pr;
            pr.setId(nextPrescId());
            pr.setApptId(apptId);
            pr.setPatientId(a->getPatientId());
            pr.setDoctorId(d->getId());
            pr.setDate(today);
            pr.setMedicines(meds);
            pr.setNotes(notes);

            gPrescriptions.add(pr);
            FileHandler::savePrescriptions(gPrescriptions);
            cout << "Prescription saved successfully!" << endl;
        }

        
        else if (choice == 5)
        {
            int patId;
            cout << "Enter Patient ID: ";
            cin >> patId;

            Patient* p = gPatients.findById(patId);

            if (!p)
            {
                cout << "Patient not found." << endl;
                continue;
            }

            bool authorized = false;

            for (int i = 0; i < gAppointments.size(); i++)
            {
                if (gAppointments[i].getPatientId() == patId
                    && gAppointments[i].getDoctorId() == d->getId()
                    && strcmp(gAppointments[i].getStatus(), "completed") == 0)
                {
                    authorized = true;
                    break;
                }
            }

            if (!authorized)
            {
                cout << "Access denied: no completed appointment with this patient." << endl;
                continue;
            }

            cout << "\n--- Medical Records for " << p->getName() << " ---" << endl;

            bool found = false;

            for (int i = 0; i < gPrescriptions.size(); i++)
            {
                if (gPrescriptions[i].getPatientId() == patId
                    && gPrescriptions[i].getDoctorId() == d->getId())
                {
                    cout << "Date: " << gPrescriptions[i].getDate()
                        << " | Medicines: " << gPrescriptions[i].getMedicines()
                        << " | Notes: " << gPrescriptions[i].getNotes()
                        << endl;
                    found = true;
                }
            }

            if (!found)
            {
                cout << "No records available for this patient." << endl;
            }
        }

        else
        {
            cout << "Invalid choice. Please select 1-6." << endl;
        }
    }
}



void adminMenu()
{
    int choice;

    while (true)
    {
        cout << "\n=== Admin Control Panel ===" << endl;
        cout << "1.  Add New Doctor" << endl;
        cout << "2.  Remove Doctor" << endl;
        cout << "3.  View All Patients" << endl;
        cout << "4.  View All Doctors" << endl;
        cout << "5.  View All Appointments" << endl;
        cout << "6.  View Unpaid Bills" << endl;
        cout << "7.  Discharge Patient" << endl;
        cout << "8.  Daily Revenue Report" << endl;
        cout << "9.  Security Log" << endl;
        cout << "10. Logout" << endl;
        cout << "Selection: ";
        cin >> choice;

        if (choice == 10)
        {
            cout << "Logging out..." << endl;
            break;
        }

        if (choice == 1)
        {
            char  name[60], spec[60], contact[15], pass[30];
            float fee;

            cout << "\n--- Add New Doctor ---" << endl;
            cout << "Name:                    ";
            cin.ignore();
            cin.getline(name, 60);

            cout << "Specialization:          ";
            cin.getline(spec, 60);

            cout << "Contact (11 digits):     ";
            cin >> contact;

            cout << "Password (min 6 chars):  ";
            cin >> pass;

            cout << "Consultation Fee (PKR):  ";
            cin >> fee;

            if (!Validator::validateContact(contact))
            {
                cout << "Error: Contact must be exactly 11 digits." << endl;
                continue;
            }

            if (!Validator::validatePassword(pass))
            {
                cout << "Error: Password must be at least 6 characters." << endl;
                continue;
            }

            Doctor newDoc;
            newDoc.setData(nextDoctorId(), name, spec, contact, pass, fee);
            gDoctors.add(newDoc);
            FileHandler::saveDoctors(gDoctors);

            cout << "Dr. " << name << " added successfully! ID: " << newDoc.getId() << endl;
        }

        else if (choice == 2)
        {
            cout << "\n--- Doctors List ---" << endl;

            for (int i = 0; i < gDoctors.size(); i++)
            {
                gDoctors[i].display();
            }

            int docId;
            cout << "Enter Doctor ID to remove: ";
            cin >> docId;

            bool hasPending = false;

            for (int i = 0; i < gAppointments.size(); i++)
            {
                if (gAppointments[i].getDoctorId() == docId
                    && strcmp(gAppointments[i].getStatus(), "pending") == 0)
                {
                    hasPending = true;
                    break;
                }
            }

            if (hasPending)
            {
                cout << "Cannot remove: this doctor has pending appointments." << endl;
                continue;
            }

            if (gDoctors.removeById(docId))
            {
                FileHandler::saveDoctors(gDoctors);
                cout << "Doctor removed successfully." << endl;
            }
            else
            {
                cout << "Doctor not found." << endl;
            }
        }

        else if (choice == 3)
        {
            cout << "\n--- Registered Patients ---" << endl;

            for (int i = 0; i < gPatients.size(); i++)
            {
                gPatients[i].display();
            }
        }

        else if (choice == 4)
        {
            cout << "\n--- All Doctors ---" << endl;

            for (int i = 0; i < gDoctors.size(); i++)
            {
                gDoctors[i].display();
            }
        }

        else if (choice == 5)
        {
            cout << "\n--- All Appointments ---" << endl;

            for (int i = 0; i < gAppointments.size(); i++)
            {
                cout << gAppointments[i] << endl;
            }
        }

        else if (choice == 6)
        {
            cout << "\n--- Outstanding (Unpaid) Bills ---" << endl;

            for (int i = 0; i < gBills.size(); i++)
            {
                if (strcmp(gBills[i].getStatus(), "unpaid") == 0)
                {
                    Patient* p = gPatients.findById(gBills[i].getPatientId());

                    cout << "Bill ID: " << gBills[i].getId()
                        << " | Patient: ";

                    if (p)
                    {
                        cout << p->getName();
                    }
                    else
                    {
                        cout << "?";
                    }

                    cout << " | Amount: PKR " << gBills[i].getAmount()
                        << " | Date: " << gBills[i].getDate()
                        << endl;
                }
            }
        }

        
        else if (choice == 7)
        {
            int patId;
            cout << "Enter Patient ID to discharge: ";
            cin >> patId;

            Patient* p = gPatients.findById(patId);

            if (!p)
            {
                cout << "Patient not found." << endl;
                continue;
            }

            bool canDischarge = true;

            for (int i = 0; i < gBills.size(); i++)
            {
                if (gBills[i].getPatientId() == patId
                    && strcmp(gBills[i].getStatus(), "unpaid") == 0)
                {
                    cout << "Cannot discharge: patient has unpaid bills." << endl;
                    canDischarge = false;
                    break;
                }
            }

            if (!canDischarge)
            {
                continue;
            }

            for (int i = 0; i < gAppointments.size(); i++)
            {
                if (gAppointments[i].getPatientId() == patId
                    && strcmp(gAppointments[i].getStatus(), "pending") == 0)
                {
                    cout << "Cannot discharge: patient has pending appointments." << endl;
                    canDischarge = false;
                    break;
                }
            }

            if (!canDischarge)
            {
                continue;
            }

            FileHandler::archivePatient(*p);

            char pName[60];
            strcpy(pName, p->getName());

            gPatients.removeById(patId);
            FileHandler::savePatients(gPatients);

            cout << "Patient [" << pName << "] has been discharged and records updated." << endl;
        }

        else if (choice == 8)
        {
            char rDate[15];
            cout << "Enter date (DD-MM-YYYY): ";
            cin >> rDate;

            float total = FileHandler::calculateDailyRevenue(rDate);

            cout << "\n===========================================" << endl;
            cout << "  Total Revenue on " << rDate << ": PKR " << total << endl;
            cout << "===========================================" << endl;
        }

       
        else if (choice == 9)
        {
            ifstream f("security_log.txt");

            if (!f.is_open())
            {
                cout << "No security events on record." << endl;
                continue;
            }

            char line[300];
            bool empty = true;

            while (f.getline(line, 300))
            {
                if (line[0] != '\0')
                {
                    cout << line << endl;
                    empty = false;
                }
            }

            if (empty)
            {
                cout << "No security events on record." << endl;
            }

            f.close();
        }
        else
        {
            cout << "Invalid choice. Please select 1-10." << endl;
        }
    }
}

int failedAttempts = 0;

void loginSystem()
{
    if (failedAttempts >= 3)
    {
        cout << "\n==========================================" << endl;
        cout << "  ACCOUNT LOCKED. Contact administrator." << endl;
        cout << "==========================================" << endl;
        exit(0);
    }

    int choice;

    cout << "\n=== MediCore Hospital Management System ===" << endl;
    cout << "1. Patient Login" << endl;
    cout << "2. Doctor Login" << endl;
    cout << "3. Admin Login" << endl;
    cout << "4. Register as New Patient" << endl;
    cout << "5. Exit" << endl;
    cout << "Selection: ";
    cin >> choice;

    if (choice == 5)
    {
        exit(0);
    }

    if (choice == 4)
    {
        registerPatient();
        return;
    }

    const char* role = "Unknown";
    bool        loginSuccess = false;

    if (choice == 1)
    {
        role = "Patient";
        Patient* p = loginPatient();

        if (p)
        {
            loginSuccess = true;
            patientMenu(p);
        }
    }
    else if (choice == 2)
    {
        role = "Doctor";
        Doctor* d = loginDoctor();

        if (d)
        {
            loginSuccess = true;
            doctorMenu(d);
        }
    }
    else if (choice == 3)
    {
        role = "Admin";

        if (loginAdmin())
        {
            loginSuccess = true;
            adminMenu();
        }
    }

    if (loginSuccess)
    {
        failedAttempts = 0;
    }
    else
    {
        failedAttempts++;
        int remaining = 3 - failedAttempts;
        cout << endl << "Invalid credentials! Attempts remaining: " << remaining << endl;
        FileHandler::logSecurityEvent(role, 0, "FAILED LOGIN");
    }
}

#ifndef ABDULLAH_BACKEND_ONLY
int main()
{
    loadAll();

    cout << "MediCore Hospital System " << endl;
    cout << "Default Admin --> ID: 1 | Password: abdullah999" << endl;

    while (true)
    {
        try
        {
            loginSystem();
        }
        catch (const exception& e)
        {
            cout << "System Error: " << e.what() << endl;
        }
    }

    return 0;
}
#endif