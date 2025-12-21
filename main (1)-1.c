#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ================= STRUCTS ================= */

struct StudentProfile {
    long long id;
    char name[100];
    char phone[20];
    char session[30];
};

struct Enrollment {
    long long student_id;
    char course_code[20];
    int credit;
    float marks;
    int attendance; // out of 14
};

struct Payment {
    long long student_id;
    char semester[30];
    char status[10]; // PAID / DUE
};

/* ================= GPA ================= */

float gradePoint(float m) {    //Tonmoy (Admin)
    if (m >= 93) return 4.0;
    else if (m >= 90) return 3.75;
    else if (m >= 85) return 3.5;
    else if (m >= 80) return 3.0;
    else if (m >= 75) return 2.75;
    else if (m >= 70) return 2.5;
    else if (m >= 65) return 1.25;
    else if (m >= 60) return 1.0;
    else return 0.0;
}

/* ================= LOGIN ================= */

int login(const char *file, long long id, const char *pass) {  //(Admin+Std)
    long long fid;
    char fpass[100];
    FILE *fp = fopen(file, "r");
    if (!fp) return 0;

    while (fscanf(fp, "%lld %99s", &fid, fpass) == 2) {
        if (fid == id && strcmp(fpass, pass) == 0) {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

/* ================= UTIL ================= */

int alreadyEnrolled(long long sid, const char *code) {
    struct Enrollment e;
    FILE *fp = fopen("enrollments.dat", "rb");
    if (!fp) return 0;

    while (fread(&e, sizeof(e), 1, fp)) {
        if (e.student_id == sid && strcmp(e.course_code, code) == 0) {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

int getStudentName(long long id, char *name) {
    struct StudentProfile s;
    FILE *fp = fopen("students.dat", "rb");
    if (!fp) return 0;

    while (fread(&s, sizeof(s), 1, fp)) {
        if (s.id == id) {
            strcpy(name, s.name);
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

/* ================= ADMIN ================= */

void createStudent() {   //Tonmoy (Admin)
    struct StudentProfile s;
    char pass[100];

    FILE *sf = fopen("students.dat", "ab");
    FILE *cf = fopen("student_creds.txt", "a");

    printf("Student Name: ");
    scanf(" %[^\n]", s.name);
    printf("Phone: ");
    scanf(" %[^\n]", s.phone);
    printf("Session: ");
    scanf(" %[^\n]", s.session);
    printf("Assign ID: ");
    scanf("%lld", &s.id);
    printf("Assign Password: ");
    scanf("%99s", pass);

    fwrite(&s, sizeof(s), 1, sf);
    fprintf(cf, "%lld %s\n", s.id, pass);

    fclose(sf);
    fclose(cf);

    printf("Student created successfully.\n");
}

void viewAllStudents() {
    struct StudentProfile s;
    FILE *fp = fopen("students.dat", "rb");

    printf("\n--- ALL STUDENTS ---\n");
    while (fread(&s, sizeof(s), 1, fp)) {
        printf("ID:%lld | %s | %s | %s\n",
               s.id, s.name, s.phone, s.session);
    }
    fclose(fp);
}

void enrollCourses() {  //Ahnaf (Admin)
    struct Enrollment e;
    int n;
    FILE *fp = fopen("enrollments.dat", "ab");

    printf("Student ID: ");
    scanf("%lld", &e.student_id);
    printf("Number of courses: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("Course Code: ");
        scanf(" %[^\n]", e.course_code);
        printf("Credit: ");
        scanf("%d", &e.credit);

        if (alreadyEnrolled(e.student_id, e.course_code)) {
            printf("Already enrolled\n");
            continue;
        }

        e.marks = 0;
        e.attendance = 0;
        fwrite(&e, sizeof(e), 1, fp);
        printf("Enrolled\n");
    }
    fclose(fp);
}

void updateMarks() {  //Admin
    struct Enrollment e;
    long long sid;
    char code[20];
    FILE *fp = fopen("enrollments.dat", "rb+");

    printf("Student ID: ");
    scanf("%lld", &sid);
    printf("Course Code: ");
    scanf(" %[^\n]", code);

    while (fread(&e, sizeof(e), 1, fp)) {
        if (e.student_id == sid && strcmp(e.course_code, code) == 0) {
            printf("New Marks: ");
            scanf("%f", &e.marks);
            fseek(fp, -sizeof(e), SEEK_CUR);
            fwrite(&e, sizeof(e), 1, fp);
            break;
        }
    }
    fclose(fp);
}

void updateAttendance() {  //Tonmoy (Admin)
    struct Enrollment e;
    long long sid;
    char code[20];
    FILE *fp = fopen("enrollments.dat", "rb+");//read+write in bin format

    printf("Student ID: ");
    scanf("%lld", &sid);
    printf("Course Code: ");
    scanf(" %[^\n]", code);

    while (fread(&e, sizeof(e), 1, fp)) {
        if (e.student_id == sid && strcmp(e.course_code, code) == 0) {
            printf("Attendance (Out of 14): ");
            scanf("%d", &e.attendance);
            fseek(fp, -sizeof(e), SEEK_CUR);
            fwrite(&e, sizeof(e), 1, fp);
            break;
        }
    }
    fclose(fp);
}

void setSemesterPayment() {  //Admin
    struct Payment p;
    FILE *fp = fopen("payments.dat", "ab");

    printf("Student ID: ");
    scanf("%lld", &p.student_id);
    printf("Semester: ");
    scanf(" %[^\n]", p.semester);
    printf("Status (PAID/DUE): ");
    scanf("%s", p.status);

    fwrite(&p, sizeof(p), 1, fp);
    fclose(fp);
}

/* ================= STUDENT ================= */

void viewCourses(long long sid) {  //Ahnaf (Std)
    struct Enrollment e;
    FILE *fp = fopen("enrollments.dat", "rb");
    int totalCredits = 0;

    printf("\n--- MY COURSES ---\n");
    while (fread(&e, sizeof(e), 1, fp)) {
        if (e.student_id == sid) {
            float perc = (e.attendance / 14.0f) * 100;
            char *status =
                (perc >= 80) ? "Good" :
                (perc >= 50) ? "Okay" : "Bad";

            totalCredits += e.credit;
            printf("%s | Cr:%d | Marks:%.2f | Attendance:%d/14 (%.1f%% - %s)\n",
                   e.course_code, e.credit, e.marks,
                   e.attendance, perc, status);
        }
    }
    printf("Total Credits: %d\n", totalCredits);
    fclose(fp);
}

void viewGPA(long long sid) {  //Ahnaf(Admin)
    struct Enrollment e;
    FILE *fp = fopen("enrollments.dat", "rb");
    float total = 0;
    int credits = 0;

    while (fread(&e, sizeof(e), 1, fp)) {
        if (e.student_id == sid) {
            total += gradePoint(e.marks) * e.credit;
            credits += e.credit;
        }
    }
    fclose(fp);

    if (credits)
        printf("CGPA: %.2f\n", total / credits);
}

void assumedGPACalc(long long sid) {  //Ahnaf (Std)
    struct Enrollment e;
    FILE *fp = fopen("enrollments.dat", "rb");
    float total = 0, marks;
    int credits = 0;

    printf("\n--- ASSUMED GPA CALCULATOR ---\n");
    while (fread(&e, sizeof(e), 1, fp)) {
        if (e.student_id == sid) {
            printf("Expected marks for %s: ", e.course_code);
            scanf("%f", &marks);
            total += gradePoint(marks) * e.credit;
            credits += e.credit;
        }
    }
    fclose(fp);

    if (credits)
        printf("Assumed CGPA: %.2f\n", total / credits);
}

void viewPayments(long long sid) {
    struct Payment p;
    FILE *fp = fopen("payments.dat", "rb");

    printf("\n--- SEMESTER PAYMENTS ---\n");
    while (fread(&p, sizeof(p), 1, fp)) {
        if (p.student_id == sid) {
            printf("%s : %s\n", p.semester, p.status);
        }
    }
    fclose(fp);
}

/* ================= MAIN ================= */

int main() {
    int role, opt;
    long long id;
    char pass[100], name[100];

    printf("Welcome to SLMS System User!\n");
    printf("1.Admin\n2.Student\nChoice: ");
    scanf("%d", &role);

    printf("ID: ");
    scanf("%lld", &id);
    printf("Password: ");
    scanf("%99s", pass);

    if (role == 1 && login("admin_creds.txt", id, pass)) {
        printf("\nWelcome to SLMS System version beta 1.00\n");
        do {
            printf("\n1.Create Student\n2.View Students\n3.Enroll Courses\n4.Update Marks\n5.Update Attendance\n6.Set Payment\n7.Logout\n");
            scanf("%d", &opt);

            if (opt == 1) createStudent();
            else if (opt == 2) viewAllStudents();
            else if (opt == 3) enrollCourses();
            else if (opt == 4) updateMarks();
            else if (opt == 5) updateAttendance();
            else if (opt == 6) setSemesterPayment();

        } while (opt != 7);
    }
    else if (role == 2 && login("student_creds.txt", id, pass)) {
        if (getStudentName(id, name))
            printf("\nWelcome %s to SLMS\n", name);
        else
            printf("\nWelcome to SLMS\n");

        do {
            printf("\n1.View Courses\n2.View GPA\n3.GPA Calculator\n4.View Payments\n5.Logout\n");
            scanf("%d", &opt);

            if (opt == 1) viewCourses(id);
            else if (opt == 2) viewGPA(id);
            else if (opt == 3) assumedGPACalc(id);
            else if (opt == 4) viewPayments(id);

        } while (opt != 5);
    }
    else {
        printf("Invalid login\n");
    }

    return 0;
}
