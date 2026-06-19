#ifndef DATA_H
#define DATA_H

#include <stdbool.h>

#define MAX_NAME 50
#define MAX_USERNAME 30
#define MAX_PASSWORD 30
#define MAX_COURSE_CODE 20
#define MAX_TITLE 100
#define MAX_PATH 256

typedef struct {
    int id;
    char username[MAX_USERNAME];
    char password[MAX_PASSWORD];
    int role; 
} User;

typedef struct {
    int id;
    int user_id;
    char name[MAX_NAME];
    char email[MAX_NAME];
} Admin;

typedef struct {
    int id;
    int user_id;
    char name[MAX_NAME];
    int department_id;
    double base_salary;
} Teacher;

typedef struct {
    int id;
    int user_id;
    char name[MAX_NAME];
    int department_id;
    int current_semester;
    double cgpa;
} Student;

typedef struct {
    int id;
    char name[MAX_NAME];
} Department;

typedef struct {
    int id;
    char code[MAX_COURSE_CODE];
    char title[MAX_TITLE];
    int department_id;
    int teacher_id;
    int credit_hours;
} Course;

typedef struct {
    int id; 
    int course_id;
    char title[MAX_TITLE];
    char date[MAX_NAME];
} Assignment;

typedef struct {
    int id;
    int assignment_id;
    int student_id;
    char file_path[MAX_PATH];
    int marks;
    bool checked;
} AssignmentSubmission;

typedef struct {
    int id;
    int course_id;
    char title[MAX_TITLE];
    char date_time[MAX_NAME];
} Exam;

typedef struct {
    int id;
    int course_id;
    char title[MAX_TITLE];
    char type[50];
    char file_path[MAX_PATH];
} Evaluation;

typedef struct {
    int id;
    int course_id;
    char file_path[MAX_PATH];
} CourseOutline;

typedef struct {
    int id;
    int student_id;
    double base_fee;
    double discount;
    double net_fee;
    int installments;
    double amount_paid;
} Fee;

typedef struct {
    int id;
    int student_id;
    int course_id;
    int sessional_marks;
    int mid_marks;
    int final_marks;
    int total_marks;
    char grade[5];
} Result;

typedef struct {
    int id;
    int student_id;
    int course_id;
    char date[MAX_NAME];
    bool present;
} Attendance;

typedef struct {
    int id;
    int teacher_id;
    char date[MAX_NAME];
    bool present;
} TeacherAttendance;

typedef struct {
    int id;
    int course_id;
    char day[MAX_NAME];
    char time_slot[MAX_NAME];
    char room[MAX_NAME];
} Schedule;

// Data Paths
#define USERS_DAT "dbs/users.dat"
#define ADMINS_DAT "dbs/admins.dat"
#define TEACHERS_DAT "dbs/teachers.dat"
#define STUDENTS_DAT "dbs/students.dat"
#define DEPARTMENTS_DAT "dbs/departments.dat"
#define COURSES_DAT "dbs/courses.dat"
#define ASSIGNMENTS_DAT "dbs/assignments.dat"
#define SUBMISSIONS_DAT "dbs/submissions.dat"
#define EXAMS_DAT "dbs/exams.dat"
#define RESULTS_DAT "dbs/results.dat"
#define ATTENDANCE_DAT "dbs/attendance.dat"
#define EVALUATIONS_DAT "dbs/evaluations.dat"
#define FEES_DAT "dbs/fees.dat"
#define T_ATTENDANCE_DAT "dbs/t_attendance.dat"
#define OUTLINES_DAT "dbs/outlines.dat"
#define SCHEDULE_DAT "dbs/schedule.dat"

void init_db();


int get_next_id(const char* filepath, int record_size);
int save_record(const char* filepath, void* record, int record_size);
void* load_records(const char* filepath, int record_size, int* count);
int update_record(const char* filepath, int id, void* new_record, int record_size);
int delete_record(const char* filepath, int id, int record_size);
void* find_record_by_id(const char* filepath, int record_size, int id); 

#endif
