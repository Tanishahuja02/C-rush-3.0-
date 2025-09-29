#include <stdio.h>
#include <stdlib.h>

#define MAX_PATIENTS 100
#define MAX_DOCTORS 50
#define MAX_APPOINTMENTS 200
#define MAX_BILLS 200

// Data storage
int patientId[MAX_PATIENTS], patientAge[MAX_PATIENTS], patientGender[MAX_PATIENTS], patientCount = 0;
int doctorId[MAX_DOCTORS], doctorSpec[MAX_DOCTORS], doctorCount = 0;
int appId[MAX_APPOINTMENTS], appPatient[MAX_APPOINTMENTS], appDoctor[MAX_APPOINTMENTS], appDate[MAX_APPOINTMENTS], appCount = 0;
int billPatient[MAX_BILLS], billCount = 0;
double billAmount[MAX_BILLS];

// Helpers
const char* getGender(int code) {
    if(code==1) return "Male";
    else if(code==2) return "Female";
    else return "Other";
}

const char* getSpecial(int code) {
    if(code==1) return "Cardiologist";
    else if(code==2) return "Neurologist";
    else if(code==3) return "Orthopedic";
    else return "General Physician";
}

// Add Patient
void addPatient() {
    if(patientCount>=MAX_PATIENTS){ printf("⚠ Patient limit reached!\n"); return; }
    int id, age, gender;
    printf("\n--- Add a New Patient ---\n");
    printf("Enter Patient ID: "); scanf("%d",&id);
    printf("Enter Age: "); scanf("%d",&age);
    printf("Enter Gender (1=Male, 2=Female, 3=Other): "); scanf("%d",&gender);
    patientId[patientCount] = id;
    patientAge[patientCount] = age;
    patientGender[patientCount] = gender;
    patientCount++;
    printf("✅ Patient record saved successfully!\n");
}

// Add Doctor
void addDoctor() {
    if(doctorCount>=MAX_DOCTORS){ printf("⚠ Doctor limit reached!\n"); return; }
    int id, spec;
    printf("\n--- Add a New Doctor ---\n");
    printf("Enter Doctor ID: "); scanf("%d",&id);
    printf("Enter Specialization Code (1=Cardiologist, 2=Neurologist, 3=Orthopedic, others=General): "); scanf("%d",&spec);
    doctorId[doctorCount] = id;
    doctorSpec[doctorCount] = spec;
    doctorCount++;
    printf("✅ Doctor record saved successfully!\n");
}

// Add Appointment
void addAppointment() {
    if(appCount>=MAX_APPOINTMENTS){ printf("⚠ Appointment limit reached!\n"); return; }
    int id, pid, did, date;
    printf("\n--- Schedule an Appointment ---\n");
    printf("Enter Appointment ID: "); scanf("%d",&id);
    printf("Enter Patient ID: "); scanf("%d",&pid);
    printf("Enter Doctor ID: "); scanf("%d",&did);
    printf("Enter Date (ddmmyyyy): "); scanf("%d",&date);
    appId[appCount] = id;
    appPatient[appCount] = pid;
    appDoctor[appCount] = did;
    appDate[appCount] = date;
    appCount++;
    printf("✅ Appointment scheduled successfully!\n");
}

// Add Bill
void addBill() {
    if(billCount>=MAX_BILLS){ printf("⚠ Bill limit reached!\n"); return; }
    int pid; double amt;
    printf("\n--- Generate a Bill ---\n");
    printf("Enter Patient ID: "); scanf("%d",&pid);
    printf("Enter Amount: "); scanf("%lf",&amt);
    billPatient[billCount] = pid;
    billAmount[billCount] = amt;
    billCount++;
    printf("✅ Bill saved successfully!\n");
}

// Show Patients
void showPatients() {
    if(patientCount==0){ printf("⚠ No patient records found!\n"); return; }
    printf("\n--- Patient Records ---\n");
    for(int i=0;i<patientCount;i++){
        printf("👤 Patient ID: %d\n",patientId[i]);
        printf("   Age: %d\n",patientAge[i]);
        printf("   Gender: %s\n",getGender(patientGender[i]));
        printf("----------------------------\n");
    }
}

// Show Doctors
void showDoctors() {
    if(doctorCount==0){ printf("⚠ No doctor records found!\n"); return; }
    printf("\n--- Doctor Records ---\n");
    for(int i=0;i<doctorCount;i++){
        printf("🩺 Doctor ID: %d\n",doctorId[i]);
        printf("   Specialization: %s\n",getSpecial(doctorSpec[i]));
        printf("----------------------------\n");
    }
}

// Show Appointments
void showAppointments() {
    if(appCount==0){ printf("⚠ No appointments found!\n"); return; }
    printf("\n--- Appointments ---\n");
    for(int i=0;i<appCount;i++){
        printf("📅 Appointment ID: %d\n",appId[i]);
        printf("   Date: %d\n",appDate[i]);
        // Patient info
        int foundPatient = 0;
        for(int j=0;j<patientCount;j++){
            if(patientId[j]==appPatient[i]){
                printf("👤 Patient -> ID: %d | Age: %d | Gender: %s\n",patientId[j],patientAge[j],getGender(patientGender[j]));
                foundPatient = 1;
                break;
            }
        }
        if(!foundPatient) printf("👤 Patient data not found!\n");
        // Doctor info
        int foundDoctor = 0;
        for(int j=0;j<doctorCount;j++){
            if(doctorId[j]==appDoctor[i]){
                printf("🩺 Doctor  -> ID: %d | Specialization: %s\n",doctorId[j],getSpecial(doctorSpec[j]));
                foundDoctor = 1;
                break;
            }
        }
        if(!foundDoctor) printf("🩺 Doctor data not found!\n");
        printf("----------------------------\n");
    }
}

// Show Bills
void showBills() {
    if(billCount==0){ printf("⚠ No bills found!\n"); return; }
    printf("\n--- Billing Records ---\n");
    for(int i=0;i<billCount;i++){
        printf("💳 Patient ID: %d\n",billPatient[i]);
        printf("   Amount: ₹%.2f\n",billAmount[i]);
        printf("----------------------------\n");
    }
}

// Main Menu
int main() {
    int choice;
    while(1){
        printf("\n===== HOSPITAL MANAGEMENT SYSTEM =====\n");
        printf("1. Add Patient\n");
        printf("2. Add Doctor\n");
        printf("3. Schedule Appointment\n");
        printf("4. Generate Bill\n");
        printf("5. Show All Patients\n");
        printf("6. Show All Doctors\n");
        printf("7. Show All Appointments\n");
        printf("8. Show All Bills\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d",&choice);
        switch(choice){
            case 1: addPatient(); break;
            case 2: addDoctor(); break;
            case 3: addAppointment(); break;
            case 4: addBill(); break;
            case 5: showPatients(); break;
            case 6: showDoctors(); break;
            case 7: showAppointments(); break;
            case 8: showBills(); break;
            case 0: printf("👋 Exiting... Thank you!\n"); exit(0);
            default: printf("❌ Invalid choice! Please try again.\n");
        }
    }
    return 0;
}
