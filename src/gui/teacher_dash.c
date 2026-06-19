#include <gtk/gtk.h>
#include "gui.h"

static GtkWidget* teacher_box = NULL;
static GtkWidget* content_stack = NULL;

static void on_logout_clicked(GtkWidget *widget, gpointer data) {
    (void)widget; (void)data;
    show_login_screen();
}

static void switch_view(GtkWidget *widget, gpointer view_name) {
    (void)widget;
    if (strcmp((const char*)view_name, "stats") == 0) {
        refresh_teacher_dash_stats();
    }
    gtk_stack_set_visible_child_name(GTK_STACK(content_stack), (const char*)view_name);
}

void show_teacher_dashboard() {
    if (!teacher_box) {
        teacher_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0);
        
        GtkWidget *sidebar = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
        gtk_widget_set_size_request(sidebar, 250, -1);
        gtk_container_set_border_width(GTK_CONTAINER(sidebar), 15);
        GtkStyleContext *context = gtk_widget_get_style_context(sidebar);
        gtk_style_context_add_class(context, "sidebar");
        
        GtkWidget *title = gtk_label_new("Teacher Portal");
        gtk_widget_set_halign(title, GTK_ALIGN_START);
        context = gtk_widget_get_style_context(title);
        gtk_style_context_add_class(context, "sidebar-title");
        gtk_box_pack_start(GTK_BOX(sidebar), title, FALSE, FALSE, 25);
        
        GtkWidget *btn_dash = gtk_button_new_with_label("Dashboard Overview");
        GtkWidget *btn_courses = gtk_button_new_with_label("Assigned Courses");
        GtkWidget *btn_marks = gtk_button_new_with_label("Upload Student Marks");
        GtkWidget *btn_at_s = gtk_button_new_with_label("Student Attendance");
        GtkWidget *btn_at_m = gtk_button_new_with_label("My Daily Attendance");
        GtkWidget *btn_evals = gtk_button_new_with_label("Post Assignments/Exams");
        GtkWidget *btn_outlines = gtk_button_new_with_label("Course Outlines");
        GtkWidget *btn_subs = gtk_button_new_with_label("Student Submissions");
        GtkWidget *btn_schedule = gtk_button_new_with_label("My Class Schedule");
        GtkWidget *btn_payroll = gtk_button_new_with_label("My Payroll & Salary");
        GtkWidget *btn_logout = create_button("Logout", "danger-btn");
        
        g_signal_connect(btn_dash, "clicked", G_CALLBACK(switch_view), "stats");
        g_signal_connect(btn_courses, "clicked", G_CALLBACK(switch_view), "courses");
        g_signal_connect(btn_marks, "clicked", G_CALLBACK(switch_view), "marks");
        g_signal_connect(btn_at_s, "clicked", G_CALLBACK(switch_view), "attendance");
        g_signal_connect(btn_at_m, "clicked", G_CALLBACK(switch_view), "self_at");
        g_signal_connect(btn_evals, "clicked", G_CALLBACK(switch_view), "assignments");
        g_signal_connect(btn_outlines, "clicked", G_CALLBACK(switch_view), "outlines");
        g_signal_connect(btn_subs, "clicked", G_CALLBACK(switch_view), "submissions");
        g_signal_connect(btn_schedule, "clicked", G_CALLBACK(switch_view), "schedule");
        g_signal_connect(btn_payroll, "clicked", G_CALLBACK(switch_view), "payroll");
        g_signal_connect(btn_logout, "clicked", G_CALLBACK(on_logout_clicked), NULL);
        
        gtk_box_pack_start(GTK_BOX(sidebar), btn_dash, FALSE, FALSE, 0);
        gtk_box_pack_start(GTK_BOX(sidebar), btn_courses, FALSE, FALSE, 0);
        gtk_box_pack_start(GTK_BOX(sidebar), btn_marks, FALSE, FALSE, 0);
        gtk_box_pack_start(GTK_BOX(sidebar), btn_at_s, FALSE, FALSE, 0);
        gtk_box_pack_start(GTK_BOX(sidebar), btn_at_m, FALSE, FALSE, 0);
        gtk_box_pack_start(GTK_BOX(sidebar), btn_evals, FALSE, FALSE, 0);
        gtk_box_pack_start(GTK_BOX(sidebar), btn_outlines, FALSE, FALSE, 0);
        gtk_box_pack_start(GTK_BOX(sidebar), btn_subs, FALSE, FALSE, 0);
        gtk_box_pack_start(GTK_BOX(sidebar), btn_schedule, FALSE, FALSE, 0);
        gtk_box_pack_start(GTK_BOX(sidebar), btn_payroll, FALSE, FALSE, 0);
        
        GtkWidget *spacer = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
        gtk_box_pack_start(GTK_BOX(sidebar), spacer, TRUE, TRUE, 0);
        gtk_box_pack_start(GTK_BOX(sidebar), btn_logout, FALSE, FALSE, 25);
        
        GtkWidget *scroll_sidebar = gtk_scrolled_window_new(NULL, NULL);
        gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scroll_sidebar), GTK_POLICY_NEVER, GTK_POLICY_AUTOMATIC);
        gtk_widget_set_size_request(scroll_sidebar, 250, -1);
        gtk_container_add(GTK_CONTAINER(scroll_sidebar), sidebar);
        gtk_box_pack_start(GTK_BOX(teacher_box), scroll_sidebar, FALSE, FALSE, 0);
        
        content_stack = gtk_stack_new();
        gtk_stack_set_transition_type(GTK_STACK(content_stack), GTK_STACK_TRANSITION_TYPE_CROSSFADE);
        gtk_box_pack_start(GTK_BOX(teacher_box), content_stack, TRUE, TRUE, 0);
        
        gtk_stack_add_named(GTK_STACK(content_stack), create_teacher_dash_stats_view(), "stats");
        gtk_stack_add_named(GTK_STACK(content_stack), create_teacher_courses_view(), "courses");
        gtk_stack_add_named(GTK_STACK(content_stack), create_teacher_student_attendance_view(), "attendance");
        gtk_stack_add_named(GTK_STACK(content_stack), create_teacher_my_attendance_view(), "self_at");
        gtk_stack_add_named(GTK_STACK(content_stack), create_teacher_assignments_view(), "assignments");
        gtk_stack_add_named(GTK_STACK(content_stack), create_teacher_marks_view(), "marks");
        gtk_stack_add_named(GTK_STACK(content_stack), create_teacher_outline_view(), "outlines");
        gtk_stack_add_named(GTK_STACK(content_stack), create_teacher_submissions_view(), "submissions");
        gtk_stack_add_named(GTK_STACK(content_stack), create_teacher_schedule_view(), "schedule");
        gtk_stack_add_named(GTK_STACK(content_stack), create_teacher_salary_view(), "payroll");

        gtk_stack_add_named(GTK_STACK(main_stack), teacher_box, "teacher");
    }
    gtk_widget_show_all(teacher_box);
    gtk_stack_set_visible_child_name(GTK_STACK(content_stack), "stats");
    gtk_stack_set_visible_child_name(GTK_STACK(main_stack), "teacher");
}
