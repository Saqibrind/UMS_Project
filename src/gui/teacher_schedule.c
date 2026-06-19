#include <gtk/gtk.h>
#include <string.h>
#include <stdlib.h>
#include "gui.h"
#include "data.h"

static GtkWidget *tree_view;
static GtkListStore *list_store;

static void refresh_teacher_schedule_list() {
    gtk_list_store_clear(list_store);

    int tid = -1;
    int t_count = 0;
    Teacher* ts = load_records(TEACHERS_DAT, sizeof(Teacher), &t_count);
    if(ts) {
        for(int i = 0; i < t_count; i++) {
            if(ts[i].user_id == current_user.id) { tid = ts[i].id; break; }
        }
        free(ts);
    }
    
    if (tid == -1) return;

    int c_count = 0;
    Course* cs = load_records(COURSES_DAT, sizeof(Course), &c_count);
    int teacher_courses[50];
    int tc_count = 0;
    if(cs) {
        for(int i = 0; i < c_count; i++) {
            if(cs[i].teacher_id == tid) teacher_courses[tc_count++] = cs[i].id;
        }
    }

    int count = 0;
    Schedule* schedules = load_records(SCHEDULE_DAT, sizeof(Schedule), &count);
    GtkTreeIter iter;

    for(int i = 0; i < count; i++) {
        bool belongs = false;
        char course_title[MAX_TITLE] = "Unknown";
        for(int j = 0; j < tc_count; j++) {
            if(schedules[i].course_id == teacher_courses[j]) {
                belongs = true;
                for(int k=0; k<c_count; k++) {
                    if(cs[k].id == schedules[i].course_id) {
                        strcpy(course_title, cs[k].title);
                        break;
                    }
                }
                break;
            }
        }
        if(!belongs) continue;
        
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

GtkWidget* create_teacher_schedule_view() {
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 20);
    gtk_container_set_border_width(GTK_CONTAINER(box), 30);
    
    GtkWidget *title = gtk_label_new("My Class Schedule");
    GtkStyleContext *context = gtk_widget_get_style_context(title);
    gtk_style_context_add_class(context, "title-label");
    gtk_widget_set_halign(title, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(box), title, FALSE, FALSE, 0);

    GtkWidget *btn_refresh = create_button("Refresh Schedule", "success-btn");
    g_signal_connect(btn_refresh, "clicked", G_CALLBACK(refresh_teacher_schedule_list), NULL);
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
    
    refresh_teacher_schedule_list();
    return box;
}
