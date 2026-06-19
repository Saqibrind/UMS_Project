#include <gtk/gtk.h>
#include <string.h>
#include <stdlib.h>
#include "gui.h"
#include "data.h"

static GtkWidget *tree_view;
static GtkListStore *list_store;

static void refresh_salary_list() {
    gtk_list_store_clear(list_store);
    
    int t_count = 0, at_count = 0;
    Teacher* teachers = load_records(TEACHERS_DAT, sizeof(Teacher), &t_count);
    TeacherAttendance* atts = load_records(T_ATTENDANCE_DAT, sizeof(TeacherAttendance), &at_count);
    
    GtkTreeIter iter;
    for(int i = 0; i < t_count; i++) {
        int present_days = 0;
        if (atts) {
            for(int j = 0; j < at_count; j++) {
                if (atts[j].teacher_id == teachers[i].id && atts[j].present) {
                    present_days++;
                }
            }
        }
        
        
        double bonus = present_days * 500.0;
        double final_salary = teachers[i].base_salary + bonus;
        
        char base_str[32], bonus_str[32], final_str[32];
        sprintf(base_str, "%.2f", teachers[i].base_salary);
        sprintf(bonus_str, "%.2f", bonus);
        sprintf(final_str, "%.2f", final_salary);
        
        gtk_list_store_append(list_store, &iter);
        gtk_list_store_set(list_store, &iter,
                           0, teachers[i].id,
                           1, teachers[i].name,
                           2, base_str,
                           3, present_days,
                           4, bonus_str,
                           5, final_str,
                           -1);
    }
    
    if(teachers) free(teachers);
    if(atts) free(atts);
}

GtkWidget* create_admin_salary_view() {
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 15);
    gtk_container_set_border_width(GTK_CONTAINER(box), 30);
    
    GtkWidget *title = gtk_label_new("Teacher Salary Calculation");
    GtkStyleContext *context = gtk_widget_get_style_context(title);
    gtk_style_context_add_class(context, "title-label");
    gtk_widget_set_halign(title, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(box), title, FALSE, FALSE, 0);

    GtkWidget *info_card = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    context = gtk_widget_get_style_context(info_card);
    gtk_style_context_add_class(context, "card");
    
    GtkWidget *info_lbl = gtk_label_new("Formula: Base Salary + (Present Days × 500 Bonus)");
    gtk_widget_set_halign(info_lbl, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(info_card), info_lbl, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(box), info_card, FALSE, FALSE, 0);

    GtkWidget *btn_refresh = create_button("Recalculate All", "success-btn");
    g_signal_connect(btn_refresh, "clicked", G_CALLBACK(refresh_salary_list), NULL);
    
    GtkWidget *btn_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    gtk_box_pack_start(GTK_BOX(btn_box), btn_refresh, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(box), btn_box, FALSE, FALSE, 0);

    
    list_store = gtk_list_store_new(6, G_TYPE_INT, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_INT, G_TYPE_STRING, G_TYPE_STRING);
    tree_view = gtk_tree_view_new_with_model(GTK_TREE_MODEL(list_store));
    g_object_unref(list_store);

    GtkCellRenderer *renderer = gtk_cell_renderer_text_new();
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree_view), gtk_tree_view_column_new_with_attributes("ID", renderer, "text", 0, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree_view), gtk_tree_view_column_new_with_attributes("Teacher Name", renderer, "text", 1, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree_view), gtk_tree_view_column_new_with_attributes("Base Salary", renderer, "text", 2, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree_view), gtk_tree_view_column_new_with_attributes("Present Days", renderer, "text", 3, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree_view), gtk_tree_view_column_new_with_attributes("Bonus", renderer, "text", 4, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree_view), gtk_tree_view_column_new_with_attributes("Final Salary", renderer, "text", 5, NULL));

    GtkWidget *scroll = gtk_scrolled_window_new(NULL, NULL);
    gtk_container_add(GTK_CONTAINER(scroll), tree_view);
    gtk_box_pack_start(GTK_BOX(box), scroll, TRUE, TRUE, 0);
    
    refresh_salary_list();

    return box;
}
