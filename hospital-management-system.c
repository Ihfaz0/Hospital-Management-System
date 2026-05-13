#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <conio.h>

void Welcome_Message();
void menu();
void head_Message(const char title[]);
int is_PatientID_Exists(int id);
void Register_Patient();
void Discharge_Patient();
void Display_All_Patients();
void Search_Patient_ByID();
void Update_Appointment_Time();
int is_validTime(int hour, int minute, int am_pm);
void formatTime(int hour, int minute, int am_pm, char* timeStr);
void Exit_Program();

int patientID = 0;
char patientName[50] = "";
int patientAge = 0;
char patientDisease[50] = "";
char patientAppointmentTime[10] = "";
int isAdmitted = 0;

int patientCount = 0;

int main() {
    Welcome_Message();
    getch();
    system("cls");

    int choice;
    do {
        menu();
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        if(choice == 1) {
            Register_Patient();
        }
        else if(choice == 2) {
            Discharge_Patient();
        }
        else if(choice == 3) {
            Display_All_Patients();
        }
        else if(choice == 4) {
            Search_Patient_ByID();
        }
        else if(choice == 5) {
            Update_Appointment_Time();
        }
        else if(choice == 6) {
            Exit_Program();
            break;
        }
        else {
            printf("Invalid choice! Please try again.\n");
        }

        printf("\nPress any key to continue...");
        getch();
        system("cls");
    } while(1);
    return 0;
}

void Welcome_Message() {
    int i;
    printf("\n\n");

    for(i = 0; i < 55; i++) printf("=");
    printf("\n");

    printf("\t|%43s|\n", "");
    printf("\t| HOSPITAL MANAGEMENT SYSTEM (HMS) |\n");
    printf("\t|%43s|\n", "");

    for(i = 0; i < 55; i++) printf("=");
    printf("\n\n");

    printf("\tWelcome to the Hospital Management System project!\n");
    printf("\n");
    printf("\t-> Developed by: Mohammed Abtahi Ihfaz Hoque\n");
    printf("\t-> Semester: Summer 2025\n");
    printf("\n");

    char *features[] = {
        "Register new patients",
        "Discharge patients",
        "Display all current patients",
        "Search patients by ID",
        "Update appointment times"
    };

    printf("\tThis system allows you to:\n");
    for(i = 0; i < 5; i++) {
        printf("\t- %s\n", features[i]);
    }

    printf("\n");
    printf("\tPress any key to start the system...");
}

void menu() {
    int i;
    printf("\n\n");

    for(i = 0; i < 55; i++) printf("=");
    printf("\n");

    printf("\t|%43s|\n", "");
    printf("\t| MAIN MENU |\n");
    printf("\t|%43s|\n", "");

    for(i = 0; i < 55; i++) printf("=");
    printf("\n");

    char *options[] = {
        "Register New Patient",
        "Discharge Patient",
        "Display All Patients",
        "Search by Patient ID",
        "Update Appointment Time",
        "Exit"
    };

    for(i = 0; i < 6; i++) {
        printf("\t| %d. %-40s|\n", i+1, options[i]);
    }

    for(i = 0; i < 55; i++) printf("=");
    printf("\n");
}

void head_Message(const char title[]) {
    int i;
    printf("\n\n");

    for(i = 0; i < 55; i++) printf("=");
    printf("\n");

    printf("\t| %-30s |\n", title);

    for(i = 0; i < 55; i++) printf("=");
    printf("\n");
}

int is_PatientID_Exists(int id) {
    if(patientID == id && isAdmitted) {
        return 1;
    }
    return 0;
}

void Register_Patient() {
    head_Message("Register Patient");

    if(patientCount >= 1) {
        printf("\nHospital at full capacity! Cannot admit more patients.\n");
        return;
    }

    printf("\nEnter Patient ID: ");
    scanf("%d", &patientID);

    if(is_PatientID_Exists(patientID)) {
        printf("Patient ID already exists!\n");
        return;
    }

    printf("Enter Patient Name: ");
    scanf(" %[^\n]", patientName);

    printf("Enter Patient Age: ");
    scanf("%d", &patientAge);

    printf("Enter Disease: ");
    scanf(" %[^\n]", patientDisease);

    int hour, minute, am_pm;
    printf("Enter Appointment Time:\n");
    printf("Hour (1-12): ");
    scanf("%d", &hour);
    printf("Minute (0-59): ");
    scanf("%d", &minute);
    printf("AM or PM? (0-AM, 1-PM): ");
    scanf("%d", &am_pm);

    if(!is_validTime(hour, minute, am_pm)) {
        printf("Invalid Time!\n");
        return;
    }

    formatTime(hour, minute, am_pm, patientAppointmentTime);
    isAdmitted = 1;
    patientCount++;

    printf("\nPatient registered successfully!\n");
}

void Discharge_Patient() {
    head_Message("Discharge Patient");

    if(patientCount == 0) {
        printf("\nNo patients in the hospital!\n");
        return;
    }

    int id;
    printf("\nEnter Patient ID to discharge: ");
    scanf("%d", &id);

    if(is_PatientID_Exists(id)) {
        isAdmitted = 0;
        patientCount--;
        printf("Patient discharged successfully.\n");
    } else {
        printf("Patient not found or already discharged!\n");
    }
}

void Display_All_Patients() {
    head_Message("All Admitted Patients");

    if(patientCount == 0) {
        printf("\nNo patients in the hospital!\n");
        return;
    }

    printf("\n%-5s %-10s %-20s %-5s %-20s %-12s\n",
           "Slot", "Patient ID", "Name", "Age", "Disease", "Appointment");

    int i;
    for(i = 0; i < 75; i++) printf("-");
    printf("\n");

    if(isAdmitted) {
        printf("%-5d %-10d %-20s %-5d %-20s %-12s\n",
               1, patientID, patientName, patientAge, patientDisease, patientAppointmentTime);
    } else {
        printf("No admitted patients found!\n");
    }
}

void Search_Patient_ByID() {
    head_Message("Search Patient By ID");

    if(patientCount == 0) {
        printf("\nNo patients in the hospital!\n");
        return;
    }

    int id;
    printf("\nEnter Patient ID: ");
    scanf("%d", &id);

    if(is_PatientID_Exists(id)) {
        printf("\nPatient Details:\n");
        printf("Patient ID: %d\n", patientID);
        printf("Name: %s\n", patientName);
        printf("Age: %d\n", patientAge);
        printf("Disease: %s\n", patientDisease);
        printf("Appointment Time: %s\n", patientAppointmentTime);
    } else {
        printf("Patient not found!\n");
    }
}

void Update_Appointment_Time() {
    head_Message("Update Appointment Time");

    if(patientCount == 0) {
        printf("\nNo patients in the hospital!\n");
        return;
    }

    int id;
    printf("\nEnter Patient ID to update: ");
    scanf("%d", &id);

    if(!is_PatientID_Exists(id)) {
        printf("Patient not found!\n");
        return;
    }

    int hour, minute, am_pm;
    printf("Enter New Appointment Time:\n");
    printf("Hour (1-12): ");
    scanf("%d", &hour);
    printf("Minute (0-59): ");
    scanf("%d", &minute);
    printf("AM or PM? (0-AM, 1-PM): ");
    scanf("%d", &am_pm);

    if(!is_validTime(hour, minute, am_pm)) {
        printf("Invalid Time!\n");
        return;
    }

    formatTime(hour, minute, am_pm, patientAppointmentTime);
    printf("Appointment time updated successfully.\n");
}

int is_validTime(int hour, int minute, int am_pm) {
    if(hour < 1) {
        return 0;
    }
    else if(hour > 12) {
        return 0;
    }

    if(minute < 0) {
        return 0;
    }
    else if(minute > 59) {
        return 0;
    }

    if(am_pm < 0) {
        return 0;
    }
    else if(am_pm > 1) {
        return 0;
    }

    return 1;
}

void formatTime(int hour, int minute, int am_pm, char* timeStr) {
    if(am_pm == 0) {
        sprintf(timeStr, "%d:%02d AM", hour, minute);
    }
    else {
        sprintf(timeStr, "%d:%02d PM", hour, minute);
    }
}

void Exit_Program() {
    head_Message("Thank You");
    printf("\nThank you for using the Hospital Management System!\n");

    int i;
    printf("\n");
    for(i = 0; i < 3; i++) {
        printf("Exiting");
        for(int j = 0; j < 3; j++) {
            printf(".");
            _sleep(1);
        }
        printf("\r");
    }
    printf("Goodbye! \n");
}

