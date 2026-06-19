#include <gtk/gtk.h>
#include <stdlib.h>
#include <string.h>
#include "gui.h"
#include "data.h"

static GtkListStore *att_store;

static void refresh_teacher_attendance() {
    gtk_list_store_clear(att_store);
    int count = 0;
    TeacherAttendance* atts = load_records(T_ATTENDANCE_DAT, sizeof(TeacherAttendance), &count);
    GtkTreeIter iter;
    for(int i = 0; i < count; i++) {
        char teacher_name[MAX_NAME] = "Unknown";
        Teacher *t = find_record_by_id(TEACHERS_DAT, sizeof(Teacher), atts[i].teacher_id);
        if(t) { strcpy(teacher_name, t->name); free(t); }

        gtk_list_store_append(att_store, &iter);
        gtk_list_store_set(att_store, &iter, 0, atts[i].id, 1, teacher_name, 2, atts[i].date, 3, atts[i].present ? "Present" : "Absent", -1);
    }
    if(atts) free(atts);
}

GtkWidget* create_admin_teacher_attendance_view() {
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 20);
    gtk_container_set_border_width(GTK_CONTAINER(box), 30);

    GtkWidget *title = gtk_label_new("Teacher Attendance Records");
    gtk_style_context_add_class(gtk_widget_get_style_context(title), "title-label");
    gtk_widget_set_halign(title, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(box), title, FALSE, FALSE, 0);

    att_store = gtk_list_store_new(4, G_TYPE_INT, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING);
    GtkWidget *tree = gtk_tree_view_new_with_model(GTK_TREE_MODEL(att_store));
    g_object_unref(att_store);

    GtkCellRenderer *renderer = gtk_cell_renderer_text_new();
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree), gtk_tree_view_column_new_with_attributes("ID", renderer, "text", 0, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree), gtk_tree_view_column_new_with_attributes("Teacher Name", renderer, "text", 1, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree), gtk_tree_view_column_new_with_attributes("Date", renderer, "text", 2, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree), gtk_tree_view_column_new_with_attributes("Status", renderer, "text", 3, NULL));

    GtkWidget *scroll = gtk_scrolled_window_new(NULL, NULL);
    gtk_container_add(GTK_CONTAINER(scroll), tree);
    gtk_box_pack_start(GTK_BOX(box), scroll, TRUE, TRUE, 0);

    GtkWidget *btn_refresh = create_button("Refresh Records", "success-btn");
    g_signal_connect(btn_refresh, "clicked", G_CALLBACK(refresh_teacher_attendance), NULL);
    gtk_box_pack_start(GTK_BOX(box), btn_refresh, FALSE, FALSE, 0);

    refresh_teacher_attendance();
    return box;
}
