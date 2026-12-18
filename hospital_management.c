/*
 * Hospital Management System with Emergency Priority
 * Course : Programming Fundamentals (CSP-121), IOBM
 *
 * A console program for a hospital receptionist:
 *   1. Add patient            (ID, name, age, disease, severity 1-5, days admitted)
 *   2. View all patients      (neat table)
 *   3. Search patient by ID
 *   4. Emergency list         (sorted by severity, most serious first)
 *   5. Discharge patient and print bill  (days x room charge + medicine charge)
 *   6. Save records
 *   0. Save and exit
 *
 * Records are stored in "patients.txt" and loaded again when the program starts.
 *
 * Concepts used: variables, operators, if-else, switch, loops, arrays,
 * functions, structures, file handling, pointers, input validation.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PATIENTS 100
#define NAME_LEN     50
#define DISEASE_LEN  50
#define ROOM_CHARGE  3000.0f          /* Rs. per day */
#define DATA_FILE    "patients.txt"

/* One structure holds every detail of a patient */
struct Patient {
    int  id;
    char name[NAME_LEN];
    int  age;
    char disease[DISEASE_LEN];
    int  severity;                    /* 1 (minor) to 5 (critical) */
    int  days;                        /* days admitted */
};

/* Array that stores all patients */
struct Patient patients[MAX_PATIENTS];
int count = 0;

/* ---------- input helpers (validation) ---------- */

/* Reads a whole line safely and removes the newline */
void readLine(char *buf, int size)
{
    if (fgets(buf, size, stdin) == NULL) {
        buf[0] = '\0';
        return;
    }
    buf[strcspn(buf, "\n")] = '\0';
}

/* Keeps asking until the user types a whole number between min and max */
int readInt(const char *prompt, int min, int max)
{
    char line[64], extra;
    int value;

    while (1) {
        printf("%s", prompt);
        readLine(line, sizeof(line));
        if (sscanf(line, "%d %c", &value, &extra) == 1 &&
            value >= min && value <= max)
            return value;
        printf("  Invalid input. Enter a number from %d to %d.\n", min, max);
    }
}

/* Keeps asking until the user types a non-negative amount */
float readAmount(const char *prompt)
{
    char line[64], extra;
    float value;

    while (1) {
        printf("%s", prompt);
        readLine(line, sizeof(line));
        if (sscanf(line, "%f %c", &value, &extra) == 1 && value >= 0)
            return value;
        printf("  Invalid input. Enter an amount of 0 or more.\n");
    }
}

/* Keeps asking until the user types non-empty text (no '|' because of the file format) */
void readText(const char *prompt, char *dest, int size)
{
    while (1) {
        printf("%s", prompt);
        readLine(dest, size);
        if (dest[0] != '\0' && strchr(dest, '|') == NULL)
            return;
        printf("  Invalid input. Text cannot be empty or contain '|'.\n");
    }
}

/* ---------- helpers ---------- */

/* Returns the index of the patient with this ID, or -1 if not found */
int findPatient(int id)
{
    int i;
    for (i = 0; i < count; i++)
        if (patients[i].id == id)
            return i;
    return -1;
}

const char *severityLabel(int s)
{
    switch (s) {
        case 5:  return "Critical";
        case 4:  return "Serious";
        case 3:  return "Moderate";
        case 2:  return "Mild";
        default: return "Minor";
    }
}

void printTableHeader(void)
{
    printf("\n%-6s %-20s %-4s %-18s %-12s %-5s\n",
           "ID", "Name", "Age", "Disease", "Severity", "Days");
    printf("------------------------------------------------------------------------\n");
}

/* A pointer is used so the whole structure is not copied */
void printPatientRow(const struct Patient *p)
{
    char sev[20];
    sprintf(sev, "%d (%s)", p->severity, severityLabel(p->severity));
    printf("%-6d %-20.20s %-4d %-18.18s %-12s %-5d\n",
           p->id, p->name, p->age, p->disease, sev, p->days);
}

/* ---------- file handling ---------- */

void saveToFile(void)
{
    FILE *fp = fopen(DATA_FILE, "w");
    int i;

    if (fp == NULL) {
        printf("  Error: could not open %s for writing.\n", DATA_FILE);
        return;
    }
    for (i = 0; i < count; i++)
        fprintf(fp, "%d|%s|%d|%s|%d|%d\n",
                patients[i].id, patients[i].name, patients[i].age,
                patients[i].disease, patients[i].severity, patients[i].days);
    fclose(fp);
    printf("  %d record(s) saved to %s.\n", count, DATA_FILE);
}

void loadFromFile(void)
{
    FILE *fp = fopen(DATA_FILE, "r");
    struct Patient p;

    if (fp == NULL) {                 /* first run: no file yet */
        printf("No saved records found. Starting with an empty list.\n");
        return;
    }
    while (count < MAX_PATIENTS &&
           fscanf(fp, "%d|%49[^|]|%d|%49[^|]|%d|%d\n",
                  &p.id, p.name, &p.age, p.disease, &p.severity, &p.days) == 6) {
        patients[count++] = p;
    }
    fclose(fp);
    printf("%d record(s) loaded from %s.\n", count, DATA_FILE);
}

/* ---------- features ---------- */

void addPatient(void)
{
    struct Patient p;

    if (count >= MAX_PATIENTS) {
        printf("  The hospital is full. Cannot add more patients.\n");
        return;
    }

    printf("\n--- Add Patient ---\n");
    p.id = readInt("Patient ID (1-99999)       : ", 1, 99999);
    if (findPatient(p.id) != -1) {
        printf("  A patient with ID %d already exists.\n", p.id);
        return;
    }
    readText("Name                       : ", p.name, NAME_LEN);
    p.age      = readInt("Age (0-120)               : ", 0, 120);
    readText("Disease                    : ", p.disease, DISEASE_LEN);
    p.severity = readInt("Severity (1=minor, 5=critical): ", 1, 5);
    p.days     = readInt("Days admitted (0-365)      : ", 0, 365);

    patients[count++] = p;
    printf("  Patient %s added successfully.\n", p.name);
}

void viewAllPatients(void)
{
    int i;

    printf("\n--- All Patients (%d) ---\n", count);
    if (count == 0) {
        printf("  No patients registered.\n");
        return;
    }
    printTableHeader();
    for (i = 0; i < count; i++)
        printPatientRow(&patients[i]);
}

void searchPatient(void)
{
    int id, index;

    printf("\n--- Search Patient ---\n");
    id = readInt("Enter patient ID: ", 1, 99999);
    index = findPatient(id);

    if (index == -1) {
        printf("  Patient not found.\n");
        return;
    }
    printTableHeader();
    printPatientRow(&patients[index]);
}

/* Sorts a COPY of the array (bubble sort, severity high to low) so the
   original registration order is not disturbed. */
void emergencyList(void)
{
    struct Patient sorted[MAX_PATIENTS], temp;
    int i, j;

    printf("\n--- Emergency List (Most Serious First) ---\n");
    if (count == 0) {
        printf("  No patients registered.\n");
        return;
    }

    for (i = 0; i < count; i++)
        sorted[i] = patients[i];

    for (i = 0; i < count - 1; i++)
        for (j = 0; j < count - 1 - i; j++)
            if (sorted[j].severity < sorted[j + 1].severity) {
                temp = sorted[j];
                sorted[j] = sorted[j + 1];
                sorted[j + 1] = temp;
            }

    printTableHeader();
    for (i = 0; i < count; i++)
        printPatientRow(&sorted[i]);
}

void dischargePatient(void)
{
    int id, index, i;
    float roomTotal, medicine, bill;
    char answer[16];

    printf("\n--- Discharge Patient ---\n");
    id = readInt("Enter patient ID: ", 1, 99999);
    index = findPatient(id);

    if (index == -1) {
        printf("  Patient not found.\n");
        return;
    }

    printTableHeader();
    printPatientRow(&patients[index]);

    medicine = readAmount("\nMedicine charge (Rs.): ");

    /* Bill = (days admitted x room charge per day) + medicine charge */
    roomTotal = patients[index].days * ROOM_CHARGE;
    bill = roomTotal + medicine;

    printf("\n==================================\n");
    printf("            HOSPITAL BILL\n");
    printf("==================================\n");
    printf(" Patient ID   : %d\n", patients[index].id);
    printf(" Name         : %s\n", patients[index].name);
    printf(" Disease      : %s\n", patients[index].disease);
    printf("----------------------------------\n");
    printf(" Room charge  : %d day(s) x Rs. %.2f\n", patients[index].days, ROOM_CHARGE);
    printf(" Room total   : Rs. %.2f\n", roomTotal);
    printf(" Medicine     : Rs. %.2f\n", medicine);
    printf("----------------------------------\n");
    printf(" TOTAL BILL   : Rs. %.2f\n", bill);
    printf("==================================\n");

    printf("\nConfirm discharge? (y/n): ");
    readLine(answer, sizeof(answer));
    if (tolower((unsigned char)answer[0]) != 'y') {
        printf("  Discharge cancelled. Patient stays admitted.\n");
        return;
    }

    /* remove the patient by shifting the rest of the array left */
    for (i = index; i < count - 1; i++)
        patients[i] = patients[i + 1];
    count--;

    saveToFile();
    printf("  Patient discharged.\n");
}

/* ---------- main menu ---------- */

void showMenu(void)
{
    printf("\n==================================\n");
    printf(" HOSPITAL MANAGEMENT SYSTEM\n");
    printf("==================================\n");
    printf(" 1. Add Patient\n");
    printf(" 2. View All Patients\n");
    printf(" 3. Search Patient by ID\n");
    printf(" 4. Emergency List (Most Serious First)\n");
    printf(" 5. Discharge Patient and Print Bill\n");
    printf(" 6. Save Records\n");
    printf(" 0. Save and Exit\n");
    printf("----------------------------------\n");
}

int main(void)
{
    int choice;

    loadFromFile();

    do {
        showMenu();
        choice = readInt(" Enter your choice: ", 0, 6);

        switch (choice) {
            case 1: addPatient();       break;
            case 2: viewAllPatients();  break;
            case 3: searchPatient();    break;
            case 4: emergencyList();    break;
            case 5: dischargePatient(); break;
            case 6: saveToFile();       break;
            case 0:
                saveToFile();
                printf("\nGoodbye! All records are saved.\n");
                break;
        }
    } while (choice != 0);

    return 0;
}
