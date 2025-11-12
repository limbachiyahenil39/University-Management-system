#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define STUDENT_FILE "students.dat"
#define FACULTY_FILE "faculty.dat"
#define FEE_FILE "fees.dat"
#define ATTENDANCE_FILE "attendance.dat"
#define COURSE_FILE "courses.dat" 
#define MARKS_FILE "marks.dat"    

struct Student {
    int id;
    char name[100];
    int course_id; 
    int admission_year;
};

struct Faculty {
    int id;
    char name[100];
    char department[50];
};

struct FeeStatus {
    int student_id;
    float total_fees;
    float paid_fees;
};

struct Attendance {
    int student_id;
    char date[11];
    char status;
};

struct Course {
    int id;
    char name[100];
    int duration_years;
    float total_fees;
};

struct Mark {
    int student_id;
    char subject_name[100];
    int marks_obtained;
    int total_marks;
};

void pressEnterToContinue() {
    printf("\nPress Enter to continue...");
    while (getchar() != '\n');
    getchar();
}

int getIntInput() {
    int value;
    char buffer[100];
    while (1) {
        if (fgets(buffer, sizeof(buffer), stdin) != NULL) {
            if (sscanf(buffer, "%d", &value) == 1) {
                return value;
            }
        }
        printf("Invalid input. Please enter a number: ");
    }
}

float getFloatInput() {
    float value;
    char buffer[100];
    while (1) {
        if (fgets(buffer, sizeof(buffer), stdin) != NULL) {
            if (sscanf(buffer, "%f", &value) == 1) {
                return value;
            }
        }
        printf("Invalid input. Please enter a number (e.g., 50000.0): ");
    }
}

int get_course_by_id(int course_id, struct Course *course_out) {
    FILE *fp = fopen(COURSE_FILE, "rb");
    if (fp == NULL) {
        return 0;
    }
    
    struct Course course;
    while(fread(&course, sizeof(struct Course), 1, fp)) {
        if(course.id == course_id) {
            *course_out = course;
            fclose(fp);
            return 1;
        }
    }
    
    fclose(fp);
    return 0;
}

void print_course_name(int course_id) {
    struct Course course;
    if(get_course_by_id(course_id, &course)) {
        printf("%s", course.name);
    } else {
        printf("Unknown (ID: %d)", course_id);
    }
}

void add_course() {
    struct Course new_course;
    FILE *fp;

    printf("\n--- Add New Course ---\n");
    printf("Enter Course ID (e.g., 101): ");
    new_course.id = getIntInput();

    printf("Enter Course Name (e.g., B.Tech CSE): ");
    fgets(new_course.name, 100, stdin);
    new_course.name[strcspn(new_course.name, "\n")] = 0;

    printf("Enter Course Duration (in years): ");
    new_course.duration_years = getIntInput();
    
    printf("Enter Total Fees for this Course: ");
    new_course.total_fees = getFloatInput();

    fp = fopen(COURSE_FILE, "ab");
    if (fp == NULL) {
        printf("Error: Could not open course file.\n");
        return;
    }

    fwrite(&new_course, sizeof(struct Course), 1, fp);
    fclose(fp);
    printf("\nCourse added successfully!\n");
}

void view_all_courses() {
    struct Course course;
    FILE *fp;
    int count = 0;

    printf("\n--- All Available Courses ---\n");
    
    fp = fopen(COURSE_FILE, "rb");
    if (fp == NULL) {
        printf("Error: No courses added yet.\n");
        return;
    }

    printf("-------------------------------------------------------------------------\n");
    printf("%-10s | %-30s | %-10s | %-15s\n", "ID", "Name", "Duration", "Total Fees");
    printf("-------------------------------------------------------------------------\n");

    while (fread(&course, sizeof(struct Course), 1, fp)) {
        printf("%-10d | %-30s | %-10d | %-15.2f\n", 
            course.id, course.name, course.duration_years, course.total_fees);
        count++;
    }

    fclose(fp);
    
    if (count == 0) {
        printf("\nNo course records found.\n");
    } else {
        printf("-------------------------------------------------------------------------\n");
    }
}

void course_menu() {
    int choice;
    do {
        printf("\n--- Course Management Menu ---\n");
        printf("1. Add New Course\n");
        printf("2. View All Courses\n");
        printf("0. Back to Main Menu\n");
        printf("Enter your choice: ");
        
        choice = getIntInput();

        switch (choice) {
            case 1:
                add_course();
                break;
            case 2:
                view_all_courses();
                break;
            case 0:
                printf("Returning to main menu...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
        if(choice != 0) pressEnterToContinue();
    } while (choice != 0);
}

void init_student_fees(int student_id, int course_id) {
    struct FeeStatus new_fee_record;
    struct Course course;
    
    new_fee_record.student_id = student_id;
    new_fee_record.paid_fees = 0.0;
    
    if (get_course_by_id(course_id, &course)) {
        new_fee_record.total_fees = course.total_fees;
    } else {
        printf("WARNING: Could not find course ID %d. Setting total fees to 0.0\n", course_id);
        new_fee_record.total_fees = 0.0;
    }

    FILE *fp = fopen(FEE_FILE, "ab");
    if (fp == NULL) {
        printf("CRITICAL ERROR: Could not create fee record for student ID %d\n", student_id);
        return;
    }
    fwrite(&new_fee_record, sizeof(struct FeeStatus), 1, fp);
    fclose(fp);
}

void pay_fee() {
    int student_id;
    float amount_to_pay;
    struct FeeStatus fees;
    FILE *fp, *temp_fp;
    int found = 0;

    printf("\n--- Pay Fees ---\n");
    printf("Enter Student ID: ");
    student_id = getIntInput();

    fp = fopen(FEE_FILE, "rb");
    temp_fp = fopen("feetemp.dat", "wb");

    if (fp == NULL || temp_fp == NULL) {
        printf("Error: Could not open fee files.\n");
        if(fp) fclose(fp);
        if(temp_fp) fclose(temp_fp);
        return;
    }

    while (fread(&fees, sizeof(struct FeeStatus), 1, fp)) {
        if (fees.student_id == student_id) {
            found = 1;
            printf("\n--- Fee Status for Student ID: %d ---\n", student_id);
            printf("Total Fees:   %.2f\n", fees.total_fees);
            printf("Paid Fees:    %.2f\n", fees.paid_fees);
            printf("Due Fees:     %.2f\n", fees.total_fees - fees.paid_fees);
            
            float due = fees.total_fees - fees.paid_fees;
            if (due <= 0) {
                printf("\nFees already cleared!\n");
            } else {
                printf("\nEnter amount to pay: ");
                amount_to_pay = getFloatInput();
                
                if (amount_to_pay > due) {
                    printf("Amount is greater than due fees. Paying only the due amount.\n");
                    fees.paid_fees += due;
                } else {
                    fees.paid_fees += amount_to_pay;
                }
                printf("\nPayment successful! New Paid Amount: %.2f\n", fees.paid_fees);
            }
        }
        fwrite(&fees, sizeof(struct FeeStatus), 1, temp_fp);
    }
    
    fclose(fp);
    fclose(temp_fp);

    if (found) {
        remove(FEE_FILE);
        rename("feetemp.dat", FEE_FILE);
    } else {
        remove("feetemp.dat");
        printf("\nNo fee record found for Student ID %d.\n", student_id);
    }
}

void view_fee_status() {
    int student_id;
    struct FeeStatus fees;
    FILE *fp;
    int found = 0;

    printf("\n--- View Fee Status ---\n");
    printf("Enter Student ID: ");
    student_id = getIntInput();

    fp = fopen(FEE_FILE, "rb");
    if (fp == NULL) {
        printf("Error: Could not open fee file.\n");
        return;
    }

    while (fread(&fees, sizeof(struct FeeStatus), 1, fp)) {
        if (fees.student_id == student_id) {
            found = 1;
            printf("\n--- Fee Status for Student ID: %d ---\n", student_id);
            printf("Total Fees:   %.2f\n", fees.total_fees);
            printf("Paid Fees:    %.2f\n", fees.paid_fees);
            printf("Due Fees:     %.2f\n", fees.total_fees - fees.paid_fees);
            break;
        }
    }
    
    fclose(fp);

    if (!found) {
        printf("\nNo fee record found for Student ID %d.\n", student_id);
    }
}

void fee_menu() {
    int choice;
    do {
        printf("\n--- Fee Management Menu ---\n");
        printf("1. Pay Fees\n");
        printf("2. View Fee Status for a Student\n");
        printf("0. Back to Main Menu\n");
        printf("Enter your choice: ");
        
        choice = getIntInput();

        switch (choice) {
            case 1:
                pay_fee();
                break;
            case 2:
                view_fee_status();
                break;
            case 0:
                printf("Returning to main menu...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
        if(choice != 0) pressEnterToContinue();
    } while (choice != 0);
}

void init_student_fees(int student_id, int course_id);

int find_student_by_id(int id_to_find, struct Student *student_out) {
    struct Student student;
    FILE *fp;
    int found = 0;

    fp = fopen(STUDENT_FILE, "rb");
    if (fp == NULL) {
        printf("Error: Could not open student file for reading.\n");
        return -1;
    }

    while (fread(&student, sizeof(struct Student), 1, fp)) {
        if (student.id == id_to_find) {
            printf("\n--- Student Found ---\n");
            printf("ID:             %d\n", student.id);
            printf("Name:           %s\n", student.name);
            printf("Admission Year: %d\n", student.admission_year);
            printf("Course:         ");
            print_course_name(student.course_id);
            printf("\n");

            if (student_out != NULL) {
                *student_out = student;
            }
            found = 1;
            break;
        }
    }

    fclose(fp);

    if (!found) {
        printf("\nNo student found with ID %d.\n", id_to_find);
        return 0;
    }
    return 1;
}

void add_student() {
    struct Student new_student;
    struct Course temp_course;
    FILE *fp;
    int selected_course_id;
    int course_found = 0;

    printf("\n--- Add New Student ---\n");
    printf("Enter Student ID: ");
    new_student.id = getIntInput();

    printf("Enter Student Name: ");
    fgets(new_student.name, 100, stdin);
    new_student.name[strcspn(new_student.name, "\n")] = 0;

    printf("Enter Admission Year: ");
    new_student.admission_year = getIntInput();

    printf("\n--- Select a Course ---\n");
    view_all_courses();
    
    while (!course_found) {
        printf("Enter Course ID from the list above: ");
        selected_course_id = getIntInput();
        
        if (get_course_by_id(selected_course_id, &temp_course)) {
            new_student.course_id = selected_course_id;
            course_found = 1;
            printf("Selected Course: %s\n", temp_course.name);
        } else {
            printf("Invalid Course ID. Please try again.\n");
        }
    }

    fp = fopen(STUDENT_FILE, "ab");
    if (fp == NULL) {
        printf("Error: Could not open student file.\n");
        return;
    }

    fwrite(&new_student, sizeof(struct Student), 1, fp);
    fclose(fp);

    init_student_fees(new_student.id, new_student.course_id);

    printf("\nStudent added successfully!\n");
}

void update_student() {
    int id_to_update;
    struct Student student;
    FILE *fp, *temp_fp;
    int found = 0;

    printf("\n--- Update Student ---\n");
    printf("Enter Student ID to update: ");
    id_to_update = getIntInput();

    fp = fopen(STUDENT_FILE, "rb");
    temp_fp = fopen("temp.dat", "wb");

    if (fp == NULL || temp_fp == NULL) {
        printf("Error: Could not open files for updating.\n");
        if(fp) fclose(fp);
        if(temp_fp) fclose(temp_fp);
        return;
    }

    while (fread(&student, sizeof(struct Student), 1, fp)) {
        if (student.id == id_to_update) {
            printf("Student Found. Enter new details:\n");
            
            printf("Enter New Name (Current: %s): ", student.name);
            fgets(student.name, 100, stdin);
            student.name[strcspn(student.name, "\n")] = 0;

            printf("Enter New Admission Year (Current: %d): ", student.admission_year);
            student.admission_year = getIntInput();
            
            printf("Note: Course cannot be updated from this menu.\n");
            
            found = 1;
        }
        fwrite(&student, sizeof(struct Student), 1, temp_fp);
    }

    fclose(fp);
    fclose(temp_fp);

    if (found) {
        remove(STUDENT_FILE);
        rename("temp.dat", STUDENT_FILE);
        printf("\nStudent record updated successfully!\n");
    } else {
        remove("temp.dat");
        printf("\nStudent with ID %d not found.\n", id_to_update);
    }
}

void delete_student() {
    int id_to_delete;
    struct Student student;
    FILE *fp, *temp_fp;
    int found = 0;

    printf("\n--- Delete Student ---\n");
    printf("Enter Student ID to delete: ");
    id_to_delete = getIntInput();

    fp = fopen(STUDENT_FILE, "rb");
    temp_fp = fopen("temp.dat", "wb");

    if (fp == NULL || temp_fp == NULL) {
        return;
    }

    while (fread(&student, sizeof(struct Student), 1, fp)) {
        if (student.id == id_to_delete) {
            found = 1;
            printf("Student '%s' (ID: %d) will be deleted.\n", student.name, student.id);
        } else {
            fwrite(&student, sizeof(struct Student), 1, temp_fp);
        }
    }

    fclose(fp);
    fclose(temp_fp);

    if (found) {
        remove(STUDENT_FILE);
        rename("temp.dat", STUDENT_FILE);
        printf("\nStudent record deleted successfully.\n");
    } else {
        remove("temp.dat");
        printf("\nStudent with ID %d not found.\n", id_to_delete);
    }
}

void student_menu() {
    int choice;
    do {
        printf("\n--- Student Management Menu ---\n");
        printf("1. Add New Student\n");
        printf("2. View Student Details\n");
        printf("3. Update Student Record\n");
        printf("4. Delete Student Record\n");
        printf("0. Back to Main Menu\n");
        printf("Enter your choice: ");
        
        choice = getIntInput();

        switch (choice) {
            case 1:
                add_student();
                break;
            case 2:
                printf("Enter Student ID to view: ");
                int id = getIntInput();
                find_student_by_id(id, NULL);
                break;
            case 3:
                update_student();
                break;
            case 4:
                delete_student();
                break;
            case 0:
                printf("Returning to main menu...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
        if(choice != 0) pressEnterToContinue();
    } while (choice != 0);
}

void add_faculty() {
    struct Faculty new_faculty;
    FILE *fp;

    printf("\n--- Add New Faculty ---\n");
    printf("Enter Faculty ID: ");
    new_faculty.id = getIntInput();

    printf("Enter Faculty Name: ");
    fgets(new_faculty.name, 100, stdin);
    new_faculty.name[strcspn(new_faculty.name, "\n")] = 0;

    printf("Enter Department: ");
    fgets(new_faculty.department, 50, stdin);
    new_faculty.department[strcspn(new_faculty.department, "\n")] = 0;

    fp = fopen(FACULTY_FILE, "ab");
    if (fp == NULL) {
        printf("Error: Could not open faculty file.\n");
        return;
    }

    fwrite(&new_faculty, sizeof(struct Faculty), 1, fp);
    fclose(fp);
    printf("\nFaculty added successfully!\n");
}

void view_all_faculty() {
    struct Faculty faculty;
    FILE *fp;
    int count = 0;

    printf("\n--- All Faculty Details ---\n");
    
    fp = fopen(FACULTY_FILE, "rb");
    if (fp == NULL) {
        printf("Error: Could not open faculty file. No faculty added yet?\n");
        return;
    }

    printf("--------------------------------------------------\n");
    printf("%-10s | %-25s | %-15s\n", "ID", "Name", "Department");
    printf("--------------------------------------------------\n");

    while (fread(&faculty, sizeof(struct Faculty), 1, fp)) {
        printf("%-10d | %-25s | %-15s\n", faculty.id, faculty.name, faculty.department);
        count++;
    }

    fclose(fp);
    
    if (count == 0) {
        printf("\nNo faculty records found.\n");
    } else {
        printf("--------------------------------------------------\n");
        printf("Total Faculty: %d\n", count);
    }
}

void faculty_menu() {
    int choice;
    do {
        printf("\n--- Faculty Management Menu ---\n");
        printf("1. Add New Faculty\n");
        printf("2. View All Faculty\n");
        printf("0. Back to Main Menu\n");
        printf("Enter your choice: ");
        
        choice = getIntInput();

        switch (choice) {
            case 1:
                add_faculty();
                break;
            case 2:
                view_all_faculty();
                break;
            case 0:
                printf("Returning to main menu...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
        if(choice != 0) pressEnterToContinue();
    } while (choice != 0);
}

void mark_attendance() {
    struct Attendance new_attendance;
    FILE *fp;
    
    printf("\n--- Mark Attendance ---\n");
    
    printf("Enter Student ID: ");
    new_attendance.student_id = getIntInput();
    
    if (find_student_by_id(new_attendance.student_id, NULL) <= 0) {
        printf("Cannot mark attendance: Student ID not found.\n");
        return;
    }

    printf("Enter Date (YYYY-MM-DD): ");
    fgets(new_attendance.date, 11, stdin);
    new_attendance.date[strcspn(new_attendance.date, "\n")] = 0;

    printf("Enter Status (P for Present, A for Absent): ");
    char status_input[10];
    fgets(status_input, 10, stdin);
    new_attendance.status = status_input[0]; 

    if (new_attendance.status != 'P' && new_attendance.status != 'p' &&
        new_attendance.status != 'A' && new_attendance.status != 'a') {
        printf("Invalid status. Defaulting to Absent (A).\n");
        new_attendance.status = 'A';
    }
    new_attendance.status = toupper(new_attendance.status); 

    fp = fopen(ATTENDANCE_FILE, "ab");
    if (fp == NULL) {
        printf("Error: Could not open attendance file.\n");
        return;
    }

    fwrite(&new_attendance, sizeof(struct Attendance), 1, fp);
    fclose(fp);
    printf("\nAttendance marked successfully for Student ID %d.\n", new_attendance.student_id);
}

void view_student_attendance() {
    int student_id;
    struct Attendance attendance;
    FILE *fp;
    int count = 0;
    int present = 0;
    int absent = 0;

    printf("\n--- View Student Attendance ---\n");
    printf("Enter Student ID: ");
    student_id = getIntInput();

    if (find_student_by_id(student_id, NULL) <= 0) {
        printf("Cannot view attendance: Student ID not found.\n");
        return;
    }

    fp = fopen(ATTENDANCE_FILE, "rb");
    if (fp == NULL) {
        printf("Error: Could not open attendance file. No attendance marked yet?\n");
        return;
    }

    printf("\n--- Attendance Report for Student ID: %d ---\n", student_id);
    printf("---------------------------\n");
    printf("%-12s | %-8s\n", "Date", "Status");
    printf("---------------------------\n");

    while (fread(&attendance, sizeof(struct Attendance), 1, fp)) {
        if (attendance.student_id == student_id) {
            printf("%-12s | %-8c\n", attendance.date, attendance.status);
            count++;
            if (attendance.status == 'P') present++;
            if (attendance.status == 'A') absent++;
        }
    }
    
    fclose(fp);

    if (count == 0) {
        printf("\nNo attendance records found for this student.\n");
    } else {
        printf("---------------------------\n");
        printf("Total Records: %d\n", count);
        printf("Present: %d\n", present);
        printf("Absent:  %d\n", absent);
        if (count > 0) {
            printf("Percentage: %.2f%%\n", ((float)present / count) * 100);
        }
    }
}

void attendance_menu() {
    int choice;
    do {
        printf("\n--- Attendance Management Menu ---\n");
        printf("1. Mark Attendance\n");
        printf("2. View Attendance for a Student\n");
        printf("0. Back to Main Menu\n");
        printf("Enter your choice: ");
        
        choice = getIntInput();

        switch (choice) {
            case 1:
                mark_attendance();
                break;
            case 2:
                view_student_attendance();
                break;
            case 0:
                printf("Returning to main menu...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
        if(choice != 0) pressEnterToContinue();
    } while (choice != 0);
}

void enter_marks() {
    struct Mark new_mark;
    FILE *fp;
    
    printf("\n--- Enter Marks ---\n");
    
    printf("Enter Student ID: ");
    new_mark.student_id = getIntInput();
    
    if (find_student_by_id(new_mark.student_id, NULL) <= 0) {
        printf("Cannot enter marks: Student ID not found.\n");
        return;
    }

    printf("Enter Subject Name (e.g., C Programming): ");
    fgets(new_mark.subject_name, 100, stdin);
    new_mark.subject_name[strcspn(new_mark.subject_name, "\n")] = 0;

    printf("Enter Marks Obtained: ");
    new_mark.marks_obtained = getIntInput();
    
    printf("Enter Total Marks for this Subject (e.g., 100): ");
    new_mark.total_marks = getIntInput();

    fp = fopen(MARKS_FILE, "ab");
    if (fp == NULL) {
        printf("Error: Could not open marks file.\n");
        return;
    }

    fwrite(&new_mark, sizeof(struct Mark), 1, fp);
    fclose(fp);
    printf("\nMarks entered successfully for Student ID %d.\n", new_mark.student_id);
}

void view_student_marksheet() {
    int student_id;
    struct Student student;
    struct Mark mark;
    FILE *fp;
    
    int total_marks_obtained = 0;
    int total_max_marks = 0;
    int count = 0;

    printf("\n--- View Student Marksheet ---\n");
    printf("Enter Student ID: ");
    student_id = getIntInput();

    if (find_student_by_id(student_id, &student) <= 0) {
        printf("Cannot view marksheet: Student ID not found.\n");
        return;
    }
    
    fp = fopen(MARKS_FILE, "rb");
    if (fp == NULL) {
        printf("Error: No marks have been entered for any student yet.\n");
        return;
    }

    printf("\n--- Marksheet ---\n");
    printf("-----------------------------------------------------------\n");
    printf("%-30s | %-10s | %-10s\n", "Subject", "Marks", "Total");
    printf("-----------------------------------------------------------\n");

    while (fread(&mark, sizeof(struct Mark), 1, fp)) {
        if (mark.student_id == student_id) {
            printf("%-30s | %-10d | %-10d\n", 
                mark.subject_name, mark.marks_obtained, mark.total_marks);
            total_marks_obtained += mark.marks_obtained;
            total_max_marks += mark.total_marks;
            count++;
        }
    }
    
    fclose(fp);

    if (count == 0) {
        printf("\nNo marks found for this student.\n");
    } else {
        printf("-----------------------------------------------------------\n");
        printf("%-30s | %-10d | %-10d\n", 
                "Total", total_marks_obtained, total_max_marks);
        printf("-----------------------------------------------------------\n");
        if(total_max_marks > 0) {
            float percentage = ((float)total_marks_obtained / total_max_marks) * 100.0;
            printf("Overall Percentage: %.2f%%\n", percentage);
        }
    }
}

void marks_menu() {
    int choice;
    do {
        printf("\n--- Marks & Result Menu ---\n");
        printf("1. Enter Marks for a Student\n");
        printf("2. View Student Marksheet\n");
        printf("0. Back to Main Menu\n");
        printf("Enter your choice: ");
        
        choice = getIntInput();

        switch (choice) {
            case 1:
                enter_marks();
                break;
            case 2:
                view_student_marksheet();
                break;
            case 0:
                printf("Returning to main menu...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
        if(choice != 0) pressEnterToContinue();
    } while (choice != 0);
}

int main() {
    int choice;

    do {
        printf("\n\n======================================\n");
        printf("   UNIVERSITY MANAGEMENT SYSTEM\n");
        printf("======================================\n");
        printf("1. Manage Students\n");
        printf("2. Manage Faculty\n");
        printf("3. Manage Fees\n");
        printf("4. Manage Attendance\n");
        printf("5. Manage Courses (NEW)\n");
        printf("6. Manage Marks & Results (NEW)\n");
        printf("0. Exit\n");
        printf("--------------------------------------\n");
        printf("Enter your choice: ");
        
        choice = getIntInput();

        switch (choice) {
            case 1:
                student_menu();
                break;
            case 2:
                faculty_menu();
                break;
            case 3:
                fee_menu();
                break;
            case 4:
                attendance_menu();
                break;
            case 5:
                course_menu();
                break;
            case 6:
                marks_menu();
                break;
            case 0:
                printf("\nExiting program. Goodbye!\n\n");
                break;
            default:
                printf("\nInvalid choice! Please select from 0-6.\n");
                pressEnterToContinue();
        }
    } while (choice != 0);

    return 0;
}

