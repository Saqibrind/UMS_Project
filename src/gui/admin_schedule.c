#include <gtk/gtk.h>
#include <string.h>
#include <stdlib.h>
#include "gui.h"
#include "data.h"

static GtkWidget *tree_view;
static GtkListStore *list_store;
static GtkWidget *entry_course_id;
static GtkWidget *entry_day;
static GtkWidget *entry_time;
static GtkWidget *entry_room;

static void refresh_schedule_list() {
    gtk_list_store_clear(list_store);
    int count = 0;
    Schedule* schedules = load_records(SCHEDULE_DAT, sizeof(Schedule), &count);
    GtkTreeIter iter;

    int c_count = 0;
    Course* cs = load_records(COURSES_DAT, sizeof(Course), &c_count);

    for(int i = 0; i < count; i++) {
        char course_title[MAX_TITLE] = "Unknown Course";
        if(cs) {
            for(int j = 0; j < c_count; j++) {
                if(cs[j].id == schedules[i].course_id) {
                    strcpy(course_title, cs[j].title);
                    break;
                }
            }
        }
        
        gtk_list_store_append(list_store, &iter);
        gtk_list_store_set(list_store, &iter, 
                           0, schedules[i].id, 
                           1, schedules[i].course_id, 
                           2, course_title,
                           3, schedules[i].day, 
                           4, schedules[i].time_slot, 
                           5, schedules[i].room, 
                           -1);
    }
    if(schedules) free(schedules);
    if(cs) free(cs);
}

static void on_add_schedule(GtkWidget *widget, gpointer data) {
    (void)widget; (void)data;
    
    int cid = atoi(gtk_entry_get_text(GTK_ENTRY(entry_course_id)));
    const char *day = gtk_entry_get_text(GTK_ENTRY(entry_day));
    const char *time = gtk_entry_get_text(GTK_ENTRY(entry_time));
    const char *room = gtk_entry_get_text(GTK_ENTRY(entry_room));
    
    if(cid > 0 && strlen(day) > 0 && strlen(time) > 0) {
        Schedule s;
        memset(&s, 0, sizeof(Schedule));
        s.course_id = cid;
        strncpy(s.day, day, MAX_NAME - 1);
        strncpy(s.time_slot, time, MAX_NAME - 1);
        strncpy(s.room, room, MAX_NAME - 1);
        
        save_record(SCHEDULE_DAT, &s, sizeof(Schedule));
        refresh_schedule_list();
        
        gtk_entry_set_text(GTK_ENTRY(entry_course_id), "");
        gtk_entry_set_text(GTK_ENTRY(entry_day), "");
        gtk_entry_set_text(GTK_ENTRY(entry_time), "");
        gtk_entry_set_text(GTK_ENTRY(entry_room), "");
    } else {
        GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(main_window), GTK_DIALOG_MODAL, GTK_MESSAGE_ERROR, GTK_BUTTONS_OK, "Please fill in Course ID, Day, and Time!");
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
    }
}

static void on_delete_schedule(GtkWidget *widget, gpointer data) {
    (void)widget; (void)data;
    GtkTreeSelection *selection = gtk_tree_view_get_selection(GTK_TREE_VIEW(tree_view));
    GtkTreeModel *model; GtkTreeIter iter;
    if (gtk_tree_selection_get_selected(selection, &model, &iter)) {
        int id; gtk_tree_model_get(model, &iter, 0, &id, -1);
        delete_record(SCHEDULE_DAT, id, sizeof(Schedule));
        refresh_schedule_list();
    }
}

GtkWidget* create_admin_schedule_view() {
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 20);
    gtk_container_set_border_width(GTK_CONTAINER(box), 30);
    
    GtkWidget *title = gtk_label_new("Class Schedule Management");
    GtkStyleContext *context = gtk_widget_get_style_context(title);
    gtk_style_context_add_class(context, "title-label");
    gtk_widget_set_halign(title, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(box), title, FALSE, FALSE, 0);

  
    GtkWidget *form_card = gtk_box_new(GTK_ORIENTATION_VERTICAL, 15);
    context = gtk_widget_get_style_context(form_card);
    gtk_style_context_add_class(context, "card");
    
    GtkWidget *form_title = gtk_label_new("Schedule a Class");
    gtk_widget_set_halign(form_title, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(form_card), form_title, FALSE, FALSE, 0);

    GtkWidget *row1 = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    entry_course_id = gtk_entry_new(); gtk_entry_set_placeholder_text(GTK_ENTRY(entry_course_id), "Course ID");
    entry_day = gtk_entry_new(); gtk_entry_set_placeholder_text(GTK_ENTRY(entry_day), "Day (e.g. Monday)");
    gtk_box_pack_start(GTK_BOX(row1), entry_course_id, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(row1), entry_day, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(form_card), row1, FALSE, FALSE, 0);

    GtkWidget *row2 = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    entry_time = gtk_entry_new(); gtk_entry_set_placeholder_text(GTK_ENTRY(entry_time), "Time Slot (10:00 - 11:30 AM)");
    entry_room = gtk_entry_new(); gtk_entry_set_placeholder_text(GTK_ENTRY(entry_room), "Room (e.g. Lab 2)");
    gtk_box_pack_start(GTK_BOX(row2), entry_time, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(row2), entry_room, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(form_card), row2, FALSE, FALSE, 0);

    GtkWidget *btn_row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    GtkWidget *btn_add = create_button("Add Schedule", "success-btn");
    g_signal_connect(btn_add, "clicked", G_CALLBACK(on_add_schedule), NULL);
    GtkWidget *btn_del = create_button("Remove Selected", "danger-btn");
    g_signal_connect(btn_del, "clicked", G_CALLBACK(on_delete_schedule), NULL);
    gtk_box_pack_start(GTK_BOX(btn_row), btn_add, FALSE, FALSE, 0);
    gtk_box_pack_end(GTK_BOX(btn_row), btn_del, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(form_card), btn_row, FALSE, FALSE, 0);
    
    gtk_box_pack_start(GTK_BOX(box), form_card, FALSE, FALSE, 0);

    list_store = gtk_list_store_new(6, G_TYPE_INT, G_TYPE_INT, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING);
    tree_view = gtk_tree_view_new_with_model(GTK_TREE_MODEL(list_store));
    g_object_unref(list_store);

    GtkCellRenderer *renderer = gtk_cell_renderer_text_new();
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree_view), gtk_tree_view_column_new_with_attributes("ID", renderer, "text", 0, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree_view), gtk_tree_view_column_new_with_attributes("Course ID", renderer, "text", 1, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree_view), gtk_tree_view_column_new_with_attributes("Course Title", renderer, "text", 2, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree_view), gtk_tree_view_column_new_with_attributes("Day", renderer, "text", 3, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree_view), gtk_tree_view_column_new_with_attributes("Time Slot", renderer, "text", 4, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree_view), gtk_tree_view_column_new_with_attributes("Room", renderer, "text", 5, NULL));

    GtkWidget *scroll = gtk_scrolled_window_new(NULL, NULL);
    gtk_container_add(GTK_CONTAINER(scroll), tree_view);
    gtk_box_pack_start(GTK_BOX(box), scroll, TRUE, TRUE, 0);
    
    refresh_schedule_list();
    return box;
}
