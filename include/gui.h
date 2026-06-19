#ifndef GUI_H
#define GUI_H

#include <gtk/gtk.h>
#include "data.h"

extern GtkWidget *main_window;
extern GtkWidget *main_stack;
extern User current_user;
void load_css();
void show_login_screen();
void show_admin_dashboard();
void show_teacher_dashboard();
void show_student_dashboard();


GtkWidget* create_button(const char* label, const char* css_class);
void on_open_file(GtkWidget *widget, gpointer data);

GtkWidget* create_admin_teachers_view();
GtkWidget* create_admin_students_view();
GtkWidget* create_admin_departments_view();
GtkWidget* create_admin_courses_view();
GtkWidget* create_admin_scholarships_view();
GtkWidget* create_admin_results_report_view();
GtkWidget* create_admin_finance_view();
GtkWidget* create_admin_salary_view();
GtkWidget* create_admin_dash_stats_view();
void refresh_admin_dash_stats();
GtkWidget* create_admin_teacher_attendance_view();
GtkWidget* create_admin_assign_course_view();
GtkWidget* create_admin_schedule_view();

GtkWidget* create_teacher_courses_view();
GtkWidget* create_teacher_student_attendance_view();
GtkWidget* create_teacher_my_attendance_view();
GtkWidget* create_teacher_assignments_view();
GtkWidget* create_teacher_marks_view();
GtkWidget* create_teacher_dash_stats_view();
void refresh_teacher_dash_stats();
GtkWidget* create_teacher_outline_view();
GtkWidget* create_teacher_salary_view();
GtkWidget* create_teacher_student_tracking_view();
GtkWidget* create_teacher_submissions_view();
GtkWidget* create_teacher_schedule_view();


GtkWidget* create_student_courses_view();
GtkWidget* create_student_attendance_view();
GtkWidget* create_student_assignments_view();
GtkWidget* create_student_submissions_view();
GtkWidget* create_student_results_view();
GtkWidget* create_student_finance_view();
GtkWidget* create_student_outline_view();
GtkWidget* create_student_schedule_view();

#endif
