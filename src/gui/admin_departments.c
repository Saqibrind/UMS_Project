#include <gtk/gtk.h>
#include <string.h>
#include "gui.h"
#include "data.h"

static GtkWidget *tree_view;
static GtkListStore *list_store;
static GtkWidget *entry_name;

static void refresh_dept_list() {
    gtk_list_store_clear(list_store);
    int count = 0;
    Department* depts = load_records(DEPARTMENTS_DAT, sizeof(Department), &count);
    GtkTreeIter iter;
    for(int i = 0; i < count; i++) {
        gtk_list_store_append(list_store, &iter);
        gtk_list_store_set(list_store, &iter, 0, depts[i].id, 1, depts[i].name, -1);
    }
    if(depts) free(depts);
}

static void on_add_dept(GtkWidget *widget, gpointer data) {
    (void)widget; (void)data;
    const char *name = gtk_entry_get_text(GTK_ENTRY(entry_name));
    if(strlen(name) > 0) {
        Department d = {0, ""};
        strcpy(d.name, name);
        save_record(DEPARTMENTS_DAT, &d, sizeof(Department));
        refresh_dept_list();
        gtk_entry_set_text(GTK_ENTRY(entry_name), "");
    }
}

static void on_delete_dept(GtkWidget *widget, gpointer data) {
    (void)widget; (void)data;
    GtkTreeSelection *selection = gtk_tree_view_get_selection(GTK_TREE_VIEW(tree_view));
    GtkTreeModel *model; GtkTreeIter iter;
    if (gtk_tree_selection_get_selected(selection, &model, &iter)) {
        int id; gtk_tree_model_get(model, &iter, 0, &id, -1);
        delete_record(DEPARTMENTS_DAT, id, sizeof(Department));
        refresh_dept_list();
    }
}

GtkWidget* create_admin_departments_view() {
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 20);
    gtk_container_set_border_width(GTK_CONTAINER(box), 30);
    
    GtkWidget *title = gtk_label_new("Department Management");
    GtkStyleContext *context = gtk_widget_get_style_context(title);
    gtk_style_context_add_class(context, "title-label");
    gtk_widget_set_halign(title, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(box), title, FALSE, FALSE, 0);

    
    GtkWidget *form_card = gtk_box_new(GTK_ORIENTATION_VERTICAL, 15);
    context = gtk_widget_get_style_context(form_card);
    gtk_style_context_add_class(context, "card");
    
    GtkWidget *form_title = gtk_label_new("Add New Department");
    gtk_widget_set_halign(form_title, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(form_card), form_title, FALSE, FALSE, 0);

    GtkWidget *form_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    entry_name = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry_name), "Department Name");
    
    GtkWidget *btn_add = create_button("Add Department", "success-btn");
    g_signal_connect(btn_add, "clicked", G_CALLBACK(on_add_dept), NULL);
    GtkWidget *btn_del = create_button("Remove Selected", "danger-btn");
    g_signal_connect(btn_del, "clicked", G_CALLBACK(on_delete_dept), NULL);

    gtk_box_pack_start(GTK_BOX(form_box), entry_name, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(form_box), btn_add, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(form_box), btn_del, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(form_card), form_box, FALSE, FALSE, 0);
    
    gtk_box_pack_start(GTK_BOX(box), form_card, FALSE, FALSE, 0);

    list_store = gtk_list_store_new(2, G_TYPE_INT, G_TYPE_STRING);
    tree_view = gtk_tree_view_new_with_model(GTK_TREE_MODEL(list_store));
    g_object_unref(list_store);

    GtkCellRenderer *renderer = gtk_cell_renderer_text_new();
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree_view), gtk_tree_view_column_new_with_attributes("ID", renderer, "text", 0, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree_view), gtk_tree_view_column_new_with_attributes("Name", renderer, "text", 1, NULL));

    GtkWidget *scroll = gtk_scrolled_window_new(NULL, NULL);
    gtk_container_add(GTK_CONTAINER(scroll), tree_view);
    gtk_box_pack_start(GTK_BOX(box), scroll, TRUE, TRUE, 0);
    
    refresh_dept_list();
    return box;
}
