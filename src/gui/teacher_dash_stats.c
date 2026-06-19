#include <gtk/gtk.h>
#include "gui.h"
#include "data.h"
#include <stdio.h>
#include <stdlib.h>

static GtkWidget *lbl_s_count, *lbl_c_count, *lbl_salary;

static int get_teacher_id() {
    int tid = -1;
    int count = 0;
    Teacher* ts = load_records(TEACHERS_DAT, sizeof(Teacher), &count);
    if(ts) {
        for(int i = 0; i < count; i++) {
            if(ts[i].user_id == current_user.id) {
                tid = ts[i].id;
                break;
            }
        }
        free(ts);
    }
    return tid;
}

void refresh_teacher_dash_stats() {
    int tid = get_teacher_id();
    if (tid == -1) return;

    int course_count = 0;
    int student_count = 0;
    int c_count = 0;
    Course* cs = load_records(COURSES_DAT, sizeof(Course), &c_count);
    
    int teacher_depts[50]; int dept_count = 0;
    if(cs) {
        for(int i = 0; i < c_count; i++) {
            if(cs[i].teacher_id == tid) {
                course_count++;
                bool exists = false;
                for(int j = 0; j < dept_count; j++) { if(teacher_depts[j] == cs[i].department_id) { exists = true; break; } }
                if(!exists) teacher_depts[dept_count++] = cs[i].department_id;
            }
        }
        free(cs);
    }

    int s_total = 0;
    Student* sts = load_records(STUDENTS_DAT, sizeof(Student), &s_total);
    if(sts) {
        for(int i = 0; i < s_total; i++) {
            for(int j = 0; j < dept_count; j++) {
                if(sts[i].department_id == teacher_depts[j]) {
                    student_count++;
                    break;
                }
            }
        }
        free(sts);
    }

   
    double base_sal = 0;
    int t_count = 0;
    Teacher* ts = load_records(TEACHERS_DAT, sizeof(Teacher), &t_count);
    if(ts) {
        for(int i = 0; i < t_count; i++) {
            if(ts[i].id == tid) { base_sal = ts[i].base_salary; break; }
        }
        free(ts);
    }

    int present_days = 0;
    int ta_count = 0;
    TeacherAttendance* tas = load_records(T_ATTENDANCE_DAT, sizeof(TeacherAttendance), &ta_count);
    if(tas) {
        for(int i = 0; i < ta_count; i++) {
            if(tas[i].teacher_id == tid && tas[i].present) present_days++;
        }
        free(tas);
    }
    double total_sal = base_sal + (present_days * 100.0);

    char buf[64];
    sprintf(buf, "%d", student_count);
    gtk_label_set_text(GTK_LABEL(lbl_s_count), buf);
    
    sprintf(buf, "%d", course_count);
    gtk_label_set_text(GTK_LABEL(lbl_c_count), buf);
    
    sprintf(buf, "$%.2f", total_sal);
    gtk_label_set_text(GTK_LABEL(lbl_salary), buf);
}

static GtkWidget* create_stat_card(const char* title, const char* initial_val, const char* icon_name, GtkWidget **target_label) {
    GtkWidget *card = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_widget_set_size_request(card, 180, 120);
    GtkStyleContext *context = gtk_widget_get_style_context(card);
    gtk_style_context_add_class(context, "card");

    GtkWidget *header = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    GtkWidget *icon = gtk_image_new_from_icon_name(icon_name, GTK_ICON_SIZE_LARGE_TOOLBAR);
    GtkWidget *lbl_title = gtk_label_new(title);
    gtk_style_context_add_class(gtk_widget_get_style_context(lbl_title), "card-title");
    gtk_widget_set_valign(lbl_title, GTK_ALIGN_CENTER);
    
    gtk_box_pack_start(GTK_BOX(header), icon, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(header), lbl_title, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(card), header, FALSE, FALSE, 0);

    *target_label = gtk_label_new(initial_val);
    gtk_style_context_add_class(gtk_widget_get_style_context(*target_label), "card-value");
    gtk_widget_set_valign(*target_label, GTK_ALIGN_CENTER);
    gtk_box_pack_start(GTK_BOX(card), *target_label, TRUE, TRUE, 0);

    return card;
}

GtkWidget* create_teacher_dash_stats_view() {
    GtkWidget *main_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 30);
    gtk_container_set_border_width(GTK_CONTAINER(main_box), 40);

    GtkWidget *header_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    GtkWidget *welcome_lbl = gtk_label_new("Teacher Dashboard Overview");
    gtk_style_context_add_class(gtk_widget_get_style_context(welcome_lbl), "welcome-title");
    gtk_box_pack_start(GTK_BOX(header_box), welcome_lbl, TRUE, TRUE, 0);

    GtkWidget *btn_refresh = gtk_button_new_from_icon_name("view-refresh-symbolic", GTK_ICON_SIZE_BUTTON);
    g_signal_connect(btn_refresh, "clicked", G_CALLBACK(refresh_teacher_dash_stats), NULL);
    gtk_box_pack_end(GTK_BOX(header_box), btn_refresh, FALSE, FALSE, 0);
    
    gtk_box_pack_start(GTK_BOX(main_box), header_box, FALSE, FALSE, 0);

    GtkWidget *grid = gtk_flow_box_new();
    gtk_widget_set_valign(GTK_WIDGET(grid), GTK_ALIGN_START);
    gtk_flow_box_set_max_children_per_line(GTK_FLOW_BOX(grid), 3);
    gtk_flow_box_set_selection_mode(GTK_FLOW_BOX(grid), GTK_SELECTION_NONE);
    gtk_flow_box_set_column_spacing(GTK_FLOW_BOX(grid), 20);
    gtk_flow_box_set_row_spacing(GTK_FLOW_BOX(grid), 20);

    gtk_container_add(GTK_CONTAINER(grid), create_stat_card("My Students", "0", "system-users-symbolic", &lbl_s_count));
    gtk_container_add(GTK_CONTAINER(grid), create_stat_card("My Courses", "0", "x-office-document-symbolic", &lbl_c_count));
    gtk_container_add(GTK_CONTAINER(grid), create_stat_card("Estimated Payout", "$0.00", "emblem-package-symbolic", &lbl_salary));

    gtk_box_pack_start(GTK_BOX(main_box), grid, TRUE, TRUE, 0);

    refresh_teacher_dash_stats();
    return main_box;
}
