#include <gtk/gtk.h>
#include "gui.h"

static GtkWidget* admin_box = NULL;
static GtkWidget* content_stack = NULL;

static void on_logout_clicked(GtkWidget *widget, gpointer data) {
    (void)widget; (void)data;
    show_login_screen();
}

static void switch_view(GtkWidget *widget, gpointer view_name) {
    (void)widget;
    if (strcmp((const char*)view_name, "stats") == 0) {
        refresh_admin_dash_stats();
    }
    gtk_stack_set_visible_child_name(GTK_STACK(content_stack), (const char*)view_name);
}

void show_admin_dashboard() {
    if (!admin_box) {
        admin_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0);
        
        GtkWidget *sidebar = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
        gtk_widget_set_size_request(sidebar, 250, -1);
        GtkStyleContext *context = gtk_widget_get_style_context(sidebar);
        gtk_style_context_add_class(context, "sidebar");
        
        GtkWidget *title = gtk_label_new("Admin Portal");
        gtk_widget_set_halign(title, GTK_ALIGN_START);
        context = gtk_widget_get_style_context(title);
        gtk_style_context_add_class(context, "sidebar-title");
        gtk_box_pack_start(GTK_BOX(sidebar), title, FALSE, FALSE, 15);
        
        GtkWidget *btn_dash = gtk_button_new_with_label("Dashboard Overview");
        GtkWidget *btn_assign = gtk_button_new_with_label("Assign Courses");
        GtkWidget *btn_teachers = gtk_button_new_with_label("Manage Teachers");
        GtkWidget *btn_students = gtk_button_new_with_label("Manage Students");
        GtkWidget *btn_depts = gtk_button_new_with_label("Manage Departments");
        GtkWidget *btn_courses = gtk_button_new_with_label("Manage Courses");
        GtkWidget *btn_scholarships = gtk_button_new_with_label("Scholarships (>3.0)");
        GtkWidget *btn_reports = gtk_button_new_with_label("Global Student Reports");
        GtkWidget *btn_finance = gtk_button_new_with_label("Fees Management");
        GtkWidget *btn_salary = gtk_button_new_with_label("Salary Management");
        GtkWidget *btn_attendance = gtk_button_new_with_label("Teacher Attendance");
        GtkWidget *btn_schedule = gtk_button_new_with_label("Manage Schedules");
        GtkWidget *btn_logout = create_button("Logout", "danger-btn");
        
        g_signal_connect(btn_dash, "clicked", G_CALLBACK(switch_view), "stats");
        g_signal_connect(btn_assign, "clicked", G_CALLBACK(switch_view), "assign");
        
        g_signal_connect(btn_teachers, "clicked", G_CALLBACK(switch_view), "teachers");
        g_signal_connect(btn_students, "clicked", G_CALLBACK(switch_view), "students");
        g_signal_connect(btn_depts, "clicked", G_CALLBACK(switch_view), "departments");
        g_signal_connect(btn_courses, "clicked", G_CALLBACK(switch_view), "courses");
        g_signal_connect(btn_scholarships, "clicked", G_CALLBACK(switch_view), "scholarships");
        g_signal_connect(btn_reports, "clicked", G_CALLBACK(switch_view), "reports");
        g_signal_connect(btn_finance, "clicked", G_CALLBACK(switch_view), "finance");
        g_signal_connect(btn_salary, "clicked", G_CALLBACK(switch_view), "salary");
        g_signal_connect(btn_attendance, "clicked", G_CALLBACK(switch_view), "attendance");
        g_signal_connect(btn_schedule, "clicked", G_CALLBACK(switch_view), "schedule");
        g_signal_connect(btn_logout, "clicked", G_CALLBACK(on_logout_clicked), NULL);
        
        gtk_box_pack_start(GTK_BOX(sidebar), btn_dash, FALSE, FALSE, 0);
        gtk_box_pack_start(GTK_BOX(sidebar), btn_assign, FALSE, FALSE, 0);
        gtk_box_pack_start(GTK_BOX(sidebar), btn_teachers, FALSE, FALSE, 0);
        gtk_box_pack_start(GTK_BOX(sidebar), btn_students, FALSE, FALSE, 0);
        gtk_box_pack_start(GTK_BOX(sidebar), btn_depts, FALSE, FALSE, 0);
        gtk_box_pack_start(GTK_BOX(sidebar), btn_courses, FALSE, FALSE, 0);
        gtk_box_pack_start(GTK_BOX(sidebar), btn_scholarships, FALSE, FALSE, 0);
        gtk_box_pack_start(GTK_BOX(sidebar), btn_reports, FALSE, FALSE, 0);
        gtk_box_pack_start(GTK_BOX(sidebar), btn_finance, FALSE, FALSE, 0);
        gtk_box_pack_start(GTK_BOX(sidebar), btn_salary, FALSE, FALSE, 0);
        gtk_box_pack_start(GTK_BOX(sidebar), btn_attendance, FALSE, FALSE, 0);
        gtk_box_pack_start(GTK_BOX(sidebar), btn_schedule, FALSE, FALSE, 0);
        
        GtkWidget *spacer = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
        gtk_box_pack_start(GTK_BOX(sidebar), spacer, TRUE, TRUE, 0);
        gtk_box_pack_start(GTK_BOX(sidebar), btn_logout, FALSE, FALSE, 15);
        
        GtkWidget *scroll_sidebar = gtk_scrolled_window_new(NULL, NULL);
        gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scroll_sidebar), GTK_POLICY_NEVER, GTK_POLICY_AUTOMATIC);
        gtk_widget_set_size_request(scroll_sidebar, 250, -1);
        gtk_container_add(GTK_CONTAINER(scroll_sidebar), sidebar);
        gtk_box_pack_start(GTK_BOX(admin_box), scroll_sidebar, FALSE, FALSE, 0);
        
        content_stack = gtk_stack_new();
        gtk_stack_set_transition_type(GTK_STACK(content_stack), GTK_STACK_TRANSITION_TYPE_CROSSFADE);
        gtk_box_pack_start(GTK_BOX(admin_box), content_stack, TRUE, TRUE, 0);
        
        gtk_stack_add_named(GTK_STACK(content_stack), create_admin_dash_stats_view(), "stats");
        gtk_stack_add_named(GTK_STACK(content_stack), create_admin_assign_course_view(), "assign");
        gtk_stack_add_named(GTK_STACK(content_stack), create_admin_teachers_view(), "teachers");
        gtk_stack_add_named(GTK_STACK(content_stack), create_admin_students_view(), "students");
        gtk_stack_add_named(GTK_STACK(content_stack), create_admin_departments_view(), "departments");
        gtk_stack_add_named(GTK_STACK(content_stack), create_admin_courses_view(), "courses");
        gtk_stack_add_named(GTK_STACK(content_stack), create_admin_scholarships_view(), "scholarships");
        gtk_stack_add_named(GTK_STACK(content_stack), create_admin_results_report_view(), "reports");
        gtk_stack_add_named(GTK_STACK(content_stack), create_admin_finance_view(), "finance");
        gtk_stack_add_named(GTK_STACK(content_stack), create_admin_salary_view(), "salary");
        gtk_stack_add_named(GTK_STACK(content_stack), create_admin_teacher_attendance_view(), "attendance");
        gtk_stack_add_named(GTK_STACK(content_stack), create_admin_schedule_view(), "schedule");
        
        gtk_stack_set_visible_child_name(GTK_STACK(content_stack), "stats");

        gtk_stack_add_named(GTK_STACK(main_stack), admin_box, "admin");
    }
    
    gtk_widget_show_all(admin_box);
    gtk_stack_set_visible_child_name(GTK_STACK(main_stack), "admin");
}
