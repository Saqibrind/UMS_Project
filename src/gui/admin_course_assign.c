#include <gtk/gtk.h>
#include <stdlib.h>
#include <string.h>
#include "gui.h"
#include "data.h"

static GtkListStore *student_store;
static GtkListStore *course_store;
static GtkWidget *student_tree;
static GtkWidget *course_tree;

static void refresh_data() {
    gtk_list_store_clear(student_store);
    gtk_list_store_clear(course_store);

    int s_count = 0;
    Student* sts = load_records(STUDENTS_DAT, sizeof(Student), &s_count);
    GtkTreeIter iter;
    for(int i=0; i<s_count; i++) {
        gtk_list_store_append(student_store, &iter);
        gtk_list_store_set(student_store, &iter, 0, sts[i].id, 1, sts[i].name, -1);
    }
    if(sts) free(sts);

    int c_count = 0;
    Course* cs = load_records(COURSES_DAT, sizeof(Course), &c_count);
    for(int i=0; i<c_count; i++) {
        gtk_list_store_append(course_store, &iter);
        gtk_list_store_set(course_store, &iter, 0, cs[i].id, 1, cs[i].code, 2, cs[i].title, -1);
    }
    if(cs) free(cs);
}

static void on_assign_clicked(GtkWidget *widget, gpointer data) {
    (void)widget; (void)data;
    GtkTreeSelection *s_sel = gtk_tree_view_get_selection(GTK_TREE_VIEW(student_tree));
    GtkTreeSelection *c_sel = gtk_tree_view_get_selection(GTK_TREE_VIEW(course_tree));
    GtkTreeIter s_iter, c_iter;
    GtkTreeModel *s_model, *c_model;

    if (gtk_tree_selection_get_selected(s_sel, &s_model, &s_iter) &&
        gtk_tree_selection_get_selected(c_sel, &c_model, &c_iter)) {
        
        int sid, cid;
        gtk_tree_model_get(s_model, &s_iter, 0, &sid, -1);
        gtk_tree_model_get(c_model, &c_iter, 0, &cid, -1);

        
        int r_count = 0;
        Result* results = load_records(RESULTS_DAT, sizeof(Result), &r_count);
        bool exists = false;
        if(results) {
            for(int i=0; i<r_count; i++) {
                if(results[i].student_id == sid && results[i].course_id == cid) {
                    exists = true;
                    break;
                }
            }
            free(results);
        }

        if(exists) {
            GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(main_window), GTK_DIALOG_MODAL, GTK_MESSAGE_WARNING, GTK_BUTTONS_OK, "Student is already enrolled in this course!");
            gtk_dialog_run(GTK_DIALOG(dialog));
            gtk_widget_destroy(dialog);
            return;
        }

        Result r = {0};
        r.id = get_next_id(RESULTS_DAT, sizeof(Result));
        r.student_id = sid;
        r.course_id = cid;
        strcpy(r.grade, "P"); 
        
        save_record(RESULTS_DAT, &r, sizeof(Result));

        GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(main_window), GTK_DIALOG_MODAL, GTK_MESSAGE_INFO, GTK_BUTTONS_OK, "Student Enrolled Successfully!");
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
    } else {
        GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(main_window), GTK_DIALOG_MODAL, GTK_MESSAGE_ERROR, GTK_BUTTONS_OK, "Please select both a student and a course!");
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
    }
}

GtkWidget* create_admin_assign_course_view() {
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 20);
    gtk_container_set_border_width(GTK_CONTAINER(box), 30);

    GtkWidget *title = gtk_label_new("Course Assignment (Enrollment)");
    gtk_style_context_add_class(gtk_widget_get_style_context(title), "title-label");
    gtk_widget_set_halign(title, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(box), title, FALSE, FALSE, 0);

    GtkWidget *lists_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 20);
    
    
    GtkWidget *s_vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_box_pack_start(GTK_BOX(s_vbox), gtk_label_new("Select Student"), FALSE, FALSE, 0);
    student_store = gtk_list_store_new(2, G_TYPE_INT, G_TYPE_STRING);
    student_tree = gtk_tree_view_new_with_model(GTK_TREE_MODEL(student_store));
    g_object_unref(student_store);
    gtk_tree_view_append_column(GTK_TREE_VIEW(student_tree), gtk_tree_view_column_new_with_attributes("ID", gtk_cell_renderer_text_new(), "text", 0, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(student_tree), gtk_tree_view_column_new_with_attributes("Name", gtk_cell_renderer_text_new(), "text", 1, NULL));
    GtkWidget *s_scroll = gtk_scrolled_window_new(NULL, NULL);
    gtk_container_add(GTK_CONTAINER(s_scroll), student_tree);
    gtk_box_pack_start(GTK_BOX(s_vbox), s_scroll, TRUE, TRUE, 0);
    
    
    GtkWidget *c_vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_box_pack_start(GTK_BOX(c_vbox), gtk_label_new("Select Course"), FALSE, FALSE, 0);
    course_store = gtk_list_store_new(3, G_TYPE_INT, G_TYPE_STRING, G_TYPE_STRING);
    course_tree = gtk_tree_view_new_with_model(GTK_TREE_MODEL(course_store));
    g_object_unref(course_store);
    gtk_tree_view_append_column(GTK_TREE_VIEW(course_tree), gtk_tree_view_column_new_with_attributes("ID", gtk_cell_renderer_text_new(), "text", 0, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(course_tree), gtk_tree_view_column_new_with_attributes("Code", gtk_cell_renderer_text_new(), "text", 1, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(course_tree), gtk_tree_view_column_new_with_attributes("Title", gtk_cell_renderer_text_new(), "text", 2, NULL));
    GtkWidget *c_scroll = gtk_scrolled_window_new(NULL, NULL);
    gtk_container_add(GTK_CONTAINER(c_scroll), course_tree);
    gtk_box_pack_start(GTK_BOX(c_vbox), c_scroll, TRUE, TRUE, 0);

    gtk_box_pack_start(GTK_BOX(lists_box), s_vbox, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(lists_box), c_vbox, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(box), lists_box, TRUE, TRUE, 0);

    GtkWidget *btn_assign = create_button("Enroll Student in Course", "success-btn");
    g_signal_connect(btn_assign, "clicked", G_CALLBACK(on_assign_clicked), NULL);
    gtk_box_pack_start(GTK_BOX(box), btn_assign, FALSE, FALSE, 0);

    refresh_data();
    return box;
}
