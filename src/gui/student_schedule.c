#include <gtk/gtk.h>
#include <string.h>
#include <stdlib.h>
#include "gui.h"
#include "data.h"

static GtkWidget *tree_view;
static GtkListStore *list_store;

static void refresh_student_schedule_list() {
    gtk_list_store_clear(list_store);

    int sid = -1;
    int s_count = 0;
    Student* sts = load_records(STUDENTS_DAT, sizeof(Student), &s_count);
    if(sts) {
        for(int i = 0; i < s_count; i++) {
            if(sts[i].user_id == current_user.id) { sid = sts[i].id; break; }
        }
        free(sts);
    }
    
    if (sid == -1) return;

    int r_count = 0;
    Result* results = load_records(RESULTS_DAT, sizeof(Result), &r_count);
    int enrolled_courses[50];
    int ec_count = 0;
    if(results) {
        for(int i = 0; i < r_count; i++) {
            if(results[i].student_id == sid) enrolled_courses[ec_count++] = results[i].course_id;
        }
        free(results);
    }

    int c_count = 0;
    Course* cs = load_records(COURSES_DAT, sizeof(Course), &c_count);

    int count = 0;
    Schedule* schedules = load_records(SCHEDULE_DAT, sizeof(Schedule), &count);
    GtkTreeIter iter;

    for(int i = 0; i < count; i++) {
        bool enrolled = false;
        char course_title[MAX_TITLE] = "Unknown";
        for(int j = 0; j < ec_count; j++) {
            if(schedules[i].course_id == enrolled_courses[j]) {
                enrolled = true;
                if(cs) {
                    for(int k=0; k<c_count; k++) {
                        if(cs[k].id == schedules[i].course_id) {
                            strcpy(course_title, cs[k].title);
                            break;
                        }
                    }
                }
                break;
            }
        }
        if(!enrolled) continue;
        
        gtk_list_store_append(list_store, &iter);
        gtk_list_store_set(list_store, &iter, 
                           0, course_title,
                           1, schedules[i].day, 
                           2, schedules[i].time_slot, 
                           3, schedules[i].room, 
                           -1);
    }
    if(schedules) free(schedules);
    if(cs) free(cs);
}

GtkWidget* create_student_schedule_view() {
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 20);
    gtk_container_set_border_width(GTK_CONTAINER(box), 30);
    
    GtkWidget *title = gtk_label_new("My Class Schedule");
    GtkStyleContext *context = gtk_widget_get_style_context(title);
    gtk_style_context_add_class(context, "title-label");
    gtk_widget_set_halign(title, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(box), title, FALSE, FALSE, 0);

    GtkWidget *btn_refresh = create_button("Refresh Schedule", "success-btn");
    g_signal_connect(btn_refresh, "clicked", G_CALLBACK(refresh_student_schedule_list), NULL);
    GtkWidget *btn_row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0);
    gtk_box_pack_start(GTK_BOX(btn_row), btn_refresh, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(box), btn_row, FALSE, FALSE, 0);

    list_store = gtk_list_store_new(4, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING);
    tree_view = gtk_tree_view_new_with_model(GTK_TREE_MODEL(list_store));
    g_object_unref(list_store);

    GtkCellRenderer *renderer = gtk_cell_renderer_text_new();
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree_view), gtk_tree_view_column_new_with_attributes("Course Title", renderer, "text", 0, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree_view), gtk_tree_view_column_new_with_attributes("Day", renderer, "text", 1, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree_view), gtk_tree_view_column_new_with_attributes("Time Slot", renderer, "text", 2, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree_view), gtk_tree_view_column_new_with_attributes("Room", renderer, "text", 3, NULL));

    GtkWidget *scroll = gtk_scrolled_window_new(NULL, NULL);
    gtk_container_add(GTK_CONTAINER(scroll), tree_view);
    gtk_box_pack_start(GTK_BOX(box), scroll, TRUE, TRUE, 0);
    
    refresh_student_schedule_list();
    return box;
}
