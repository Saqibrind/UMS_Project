#include <gtk/gtk.h>
#include <string.h>
#include <stdlib.h>
#include "gui.h"
#include "data.h"

static GtkWidget *tree_view;
static GtkListStore *list_store;
static GtkWidget *entry_code;
static GtkWidget *entry_title;
static GtkWidget *entry_credits;
static GtkWidget *entry_dept_id;
static GtkWidget *entry_teacher_id;

static void refresh_course_list() {
    gtk_list_store_clear(list_store);
    int count = 0;
    Course* crs = load_records(COURSES_DAT, sizeof(Course), &count);
    GtkTreeIter iter;
    for(int i = 0; i < count; i++) {
        char teacher_name[MAX_NAME] = "Unknown";
        char dept_name[MAX_NAME] = "Unknown";
        
        Teacher *t = find_record_by_id(TEACHERS_DAT, sizeof(Teacher), crs[i].teacher_id);
        if(t) { strcpy(teacher_name, t->name); free(t); }
        
        Department *d = find_record_by_id(DEPARTMENTS_DAT, sizeof(Department), crs[i].department_id);
        if(d) { strcpy(dept_name, d->name); free(d); }

        gtk_list_store_append(list_store, &iter);
        gtk_list_store_set(list_store, &iter, 0, crs[i].id, 1, crs[i].code, 2, crs[i].title, 3, dept_name, 4, teacher_name, 5, crs[i].credit_hours, -1);
    }
    if(crs) free(crs);
}

static void on_add_course(GtkWidget *widget, gpointer data) {
    (void)widget; (void)data;
    Course c = {0, "", "", 0, 0, 0};
    strcpy(c.code, gtk_entry_get_text(GTK_ENTRY(entry_code)));
    strcpy(c.title, gtk_entry_get_text(GTK_ENTRY(entry_title)));
    c.credit_hours = atoi(gtk_entry_get_text(GTK_ENTRY(entry_credits)));
    c.department_id = atoi(gtk_entry_get_text(GTK_ENTRY(entry_dept_id)));
    c.teacher_id = atoi(gtk_entry_get_text(GTK_ENTRY(entry_teacher_id)));
    
    if(strlen(c.title) > 0) {
        save_record(COURSES_DAT, &c, sizeof(Course));
        refresh_course_list();
        gtk_entry_set_text(GTK_ENTRY(entry_code), "");
        gtk_entry_set_text(GTK_ENTRY(entry_title), "");
        gtk_entry_set_text(GTK_ENTRY(entry_credits), "");
        gtk_entry_set_text(GTK_ENTRY(entry_dept_id), "");
        gtk_entry_set_text(GTK_ENTRY(entry_teacher_id), "");
    }
}

static void on_delete_course(GtkWidget *widget, gpointer data) {
    (void)widget; (void)data;
    GtkTreeSelection *selection = gtk_tree_view_get_selection(GTK_TREE_VIEW(tree_view));
    GtkTreeModel *model; GtkTreeIter iter;
    if (gtk_tree_selection_get_selected(selection, &model, &iter)) {
        int id; gtk_tree_model_get(model, &iter, 0, &id, -1);
        delete_record(COURSES_DAT, id, sizeof(Course));
        refresh_course_list();
    }
}

GtkWidget* create_admin_courses_view() {
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 20);
    gtk_container_set_border_width(GTK_CONTAINER(box), 30);
    
    GtkWidget *title = gtk_label_new("Course & Assignment Management");
    GtkStyleContext *context = gtk_widget_get_style_context(title);
    gtk_style_context_add_class(context, "title-label");
    gtk_widget_set_halign(title, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(box), title, FALSE, FALSE, 0);

    
    GtkWidget *form_card = gtk_box_new(GTK_ORIENTATION_VERTICAL, 15);
    context = gtk_widget_get_style_context(form_card);
    gtk_style_context_add_class(context, "card");
    
    GtkWidget *form_title = gtk_label_new("Create or Assign Course");
    gtk_widget_set_halign(form_title, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(form_card), form_title, FALSE, FALSE, 0);

    GtkWidget *row1 = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    entry_code = gtk_entry_new(); gtk_entry_set_placeholder_text(GTK_ENTRY(entry_code), "Course Code (CS101)");
    entry_title = gtk_entry_new(); gtk_entry_set_placeholder_text(GTK_ENTRY(entry_title), "Course Title");
    gtk_box_pack_start(GTK_BOX(row1), entry_code, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(row1), entry_title, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(form_card), row1, FALSE, FALSE, 0);

    GtkWidget *row2 = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    entry_credits = gtk_entry_new(); gtk_entry_set_placeholder_text(GTK_ENTRY(entry_credits), "Credits");
    entry_dept_id = gtk_entry_new(); gtk_entry_set_placeholder_text(GTK_ENTRY(entry_dept_id), "Dept ID");
    entry_teacher_id = gtk_entry_new(); gtk_entry_set_placeholder_text(GTK_ENTRY(entry_teacher_id), "Teacher ID");
    gtk_box_pack_start(GTK_BOX(row2), entry_credits, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(row2), entry_dept_id, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(row2), entry_teacher_id, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(form_card), row2, FALSE, FALSE, 0);

    GtkWidget *btn_row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    GtkWidget *btn_add = create_button("Add/Assign Course", "success-btn");
    g_signal_connect(btn_add, "clicked", G_CALLBACK(on_add_course), NULL);
    GtkWidget *btn_del = create_button("Remove Selected", "danger-btn");
    g_signal_connect(btn_del, "clicked", G_CALLBACK(on_delete_course), NULL);
    gtk_box_pack_start(GTK_BOX(btn_row), btn_add, FALSE, FALSE, 0);
    gtk_box_pack_end(GTK_BOX(btn_row), btn_del, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(form_card), btn_row, FALSE, FALSE, 0);
    
    gtk_box_pack_start(GTK_BOX(box), form_card, FALSE, FALSE, 0);

    list_store = gtk_list_store_new(6, G_TYPE_INT, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_INT);
    tree_view = gtk_tree_view_new_with_model(GTK_TREE_MODEL(list_store));
    g_object_unref(list_store);

    GtkCellRenderer *renderer = gtk_cell_renderer_text_new();
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree_view), gtk_tree_view_column_new_with_attributes("ID", renderer, "text", 0, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree_view), gtk_tree_view_column_new_with_attributes("Code", renderer, "text", 1, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree_view), gtk_tree_view_column_new_with_attributes("Title", renderer, "text", 2, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree_view), gtk_tree_view_column_new_with_attributes("Department", renderer, "text", 3, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree_view), gtk_tree_view_column_new_with_attributes("Teacher In-charge", renderer, "text", 4, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree_view), gtk_tree_view_column_new_with_attributes("Credits", renderer, "text", 5, NULL));

    GtkWidget *scroll = gtk_scrolled_window_new(NULL, NULL);
    gtk_container_add(GTK_CONTAINER(scroll), tree_view);
    gtk_box_pack_start(GTK_BOX(box), scroll, TRUE, TRUE, 0);
    
    refresh_course_list();
    return box;
}
