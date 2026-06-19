#include <gtk/gtk.h>
#include <string.h>
#include <stdlib.h>
#include "gui.h"
#include "data.h"

static GtkWidget *tree_view;
static GtkListStore *list_store;

static void refresh_scholarship_list() {
    gtk_list_store_clear(list_store);
    int count = 0;
    Student* sts = load_records(STUDENTS_DAT, sizeof(Student), &count);
    GtkTreeIter iter;
    for(int i = 0; i < count; i++) {
        if (sts[i].cgpa >= 3.5) {
            char cgpa_str[32];
            sprintf(cgpa_str, "%.2f", sts[i].cgpa);
            gtk_list_store_append(list_store, &iter);
            gtk_list_store_set(list_store, &iter, 0, sts[i].id, 1, sts[i].name, 2, sts[i].department_id, 3, cgpa_str, -1);
        }
    }
    if(sts) free(sts);
}

GtkWidget* create_admin_scholarships_view() {
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 20);
    gtk_container_set_border_width(GTK_CONTAINER(box), 30);
    
    GtkWidget *title = gtk_label_new("Scholarship Management");
    GtkStyleContext *context = gtk_widget_get_style_context(title);
    gtk_style_context_add_class(context, "title-label");
    gtk_widget_set_halign(title, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(box), title, FALSE, FALSE, 0);

    GtkWidget *info_card = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    context = gtk_widget_get_style_context(info_card);
    gtk_style_context_add_class(context, "card");
    
    GtkWidget *info_lbl = gtk_label_new("Scholarship Tiers: GPA >= 4.0 (90% Discount), GPA >= 3.8 (50% Discount), GPA >= 3.5 (30% Discount)");
    gtk_widget_set_halign(info_lbl, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(info_card), info_lbl, FALSE, FALSE, 0);
    
    GtkWidget *btn_refresh = create_button("Refresh Database", "success-btn");
    g_signal_connect(btn_refresh, "clicked", G_CALLBACK(refresh_scholarship_list), NULL);
    gtk_box_pack_start(GTK_BOX(info_card), btn_refresh, FALSE, FALSE, 5);
    
    gtk_box_pack_start(GTK_BOX(box), info_card, FALSE, FALSE, 0);

    list_store = gtk_list_store_new(4, G_TYPE_INT, G_TYPE_STRING, G_TYPE_INT, G_TYPE_STRING);
    tree_view = gtk_tree_view_new_with_model(GTK_TREE_MODEL(list_store));
    g_object_unref(list_store);

    GtkCellRenderer *renderer = gtk_cell_renderer_text_new();
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree_view), gtk_tree_view_column_new_with_attributes("ID", renderer, "text", 0, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree_view), gtk_tree_view_column_new_with_attributes("Name", renderer, "text", 1, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree_view), gtk_tree_view_column_new_with_attributes("Dept ID", renderer, "text", 2, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree_view), gtk_tree_view_column_new_with_attributes("Current CGPA", renderer, "text", 3, NULL));

    GtkWidget *scroll = gtk_scrolled_window_new(NULL, NULL);
    gtk_container_add(GTK_CONTAINER(scroll), tree_view);
    gtk_box_pack_start(GTK_BOX(box), scroll, TRUE, TRUE, 0);
    
    refresh_scholarship_list();
    return box;
}
