#include <gtk/gtk.h>
#include "gui.h"

static GtkWidget* student_box = NULL;
static GtkWidget* content_stack = NULL;

static void on_logout_clicked(GtkWidget *widget, gpointer data) {
    (void)widget; (void)data;
    show_login_screen();
}

static void switch_view(GtkWidget *widget, gpointer view_name) {
    (void)widget;
    gtk_stack_set_visible_child_name(GTK_STACK(content_stack), (const char*)view_name);
}

void show_student_dashboard() {
    if (!student_box) {
        student_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0);
        
        GtkWidget *sidebar = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
        gtk_widget_set_size_request(sidebar, 250, -1);
        GtkStyleContext *context = gtk_widget_get_style_context(sidebar);
        gtk_style_context_add_class(context, "sidebar");
        
        GtkWidget *title = gtk_label_new("Student Portal");
        gtk_widget_set_halign(title, GTK_ALIGN_START);
        context = gtk_widget_get_style_context(title);
        gtk_style_context_add_class(context, "sidebar-title");
        gtk_box_pack_start(GTK_BOX(sidebar), title, FALSE, FALSE, 15);
        
        GtkWidget *btn_courses = gtk_button_new_with_label("Enrolled Courses");
        GtkWidget *btn_outlines = gtk_button_new_with_label("Course Outlines");
        GtkWidget *btn_attendance = gtk_button_new_with_label("My Attendance Record");
        GtkWidget *btn_assignments = gtk_button_new_with_label("Available Tasks");
        GtkWidget *btn_submissions = gtk_button_new_with_label("My Submissions");
        GtkWidget *btn_results = gtk_button_new_with_label("Results & GPA");
        GtkWidget *btn_scholarship = gtk_button_new_with_label("Scholarship Status");
        GtkWidget *btn_finance = gtk_button_new_with_label("Fees & Vouchers");
        GtkWidget *btn_schedule = gtk_button_new_with_label("My Class Schedule");
        GtkWidget *btn_logout = create_button("Logout", "danger-btn");
        
        g_signal_connect(btn_courses, "clicked", G_CALLBACK(switch_view), "courses");
        g_signal_connect(btn_outlines, "clicked", G_CALLBACK(switch_view), "outlines");
        g_signal_connect(btn_attendance, "clicked", G_CALLBACK(switch_view), "attendance");
        g_signal_connect(btn_assignments, "clicked", G_CALLBACK(switch_view), "assignments");
        g_signal_connect(btn_submissions, "clicked", G_CALLBACK(switch_view), "submissions");
        g_signal_connect(btn_results, "clicked", G_CALLBACK(switch_view), "results");
        g_signal_connect(btn_scholarship, "clicked", G_CALLBACK(switch_view), "scholarship");
        g_signal_connect(btn_finance, "clicked", G_CALLBACK(switch_view), "finance");
        g_signal_connect(btn_schedule, "clicked", G_CALLBACK(switch_view), "schedule");
        g_signal_connect(btn_logout, "clicked", G_CALLBACK(on_logout_clicked), NULL);
        
        gtk_box_pack_start(GTK_BOX(sidebar), btn_courses, FALSE, FALSE, 0);
        gtk_box_pack_start(GTK_BOX(sidebar), btn_outlines, FALSE, FALSE, 0);
        gtk_box_pack_start(GTK_BOX(sidebar), btn_attendance, FALSE, FALSE, 0);
        gtk_box_pack_start(GTK_BOX(sidebar), btn_assignments, FALSE, FALSE, 0);
        gtk_box_pack_start(GTK_BOX(sidebar), btn_submissions, FALSE, FALSE, 0);
        gtk_box_pack_start(GTK_BOX(sidebar), btn_results, FALSE, FALSE, 0);
        gtk_box_pack_start(GTK_BOX(sidebar), btn_scholarship, FALSE, FALSE, 0);
        gtk_box_pack_start(GTK_BOX(sidebar), btn_finance, FALSE, FALSE, 0);
        gtk_box_pack_start(GTK_BOX(sidebar), btn_schedule, FALSE, FALSE, 0);
        
        GtkWidget *spacer = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
        gtk_box_pack_start(GTK_BOX(sidebar), spacer, TRUE, TRUE, 0);
        gtk_box_pack_start(GTK_BOX(sidebar), btn_logout, FALSE, FALSE, 15);
        
        GtkWidget *scroll_sidebar = gtk_scrolled_window_new(NULL, NULL);
        gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scroll_sidebar), GTK_POLICY_NEVER, GTK_POLICY_AUTOMATIC);
        gtk_widget_set_size_request(scroll_sidebar, 250, -1);
        gtk_container_add(GTK_CONTAINER(scroll_sidebar), sidebar);
        gtk_box_pack_start(GTK_BOX(student_box), scroll_sidebar, FALSE, FALSE, 0);
        
        content_stack = gtk_stack_new();
        gtk_stack_set_transition_type(GTK_STACK(content_stack), GTK_STACK_TRANSITION_TYPE_CROSSFADE);
        gtk_box_pack_start(GTK_BOX(student_box), content_stack, TRUE, TRUE, 0);
        
        gtk_stack_add_named(GTK_STACK(content_stack), create_student_courses_view(), "courses");
        gtk_stack_add_named(GTK_STACK(content_stack), create_student_attendance_view(), "attendance");
        gtk_stack_add_named(GTK_STACK(content_stack), create_student_assignments_view(), "assignments");
        gtk_stack_add_named(GTK_STACK(content_stack), create_student_submissions_view(), "submissions");
        gtk_stack_add_named(GTK_STACK(content_stack), create_student_results_view(), "results");
        gtk_stack_add_named(GTK_STACK(content_stack), create_student_finance_view(), "finance");
        gtk_stack_add_named(GTK_STACK(content_stack), create_student_outline_view(), "outlines");
        gtk_stack_add_named(GTK_STACK(content_stack), create_student_finance_view(), "scholarship");
        gtk_stack_add_named(GTK_STACK(content_stack), create_student_schedule_view(), "schedule");
        
        gtk_stack_add_named(GTK_STACK(main_stack), student_box, "student");
    }
    gtk_widget_show_all(student_box);
    gtk_stack_set_visible_child_name(GTK_STACK(main_stack), "student");
}
