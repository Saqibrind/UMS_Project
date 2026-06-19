#include <gtk/gtk.h>
#include <string.h>
#include <stdlib.h>
#include "gui.h"
#include "data.h"

static GtkWidget *tree_view;
static GtkListStore *list_store;

static void refresh_reports_list() {
    gtk_list_store_clear(list_store);
    
    int scount=0, rcount=0;
    Student* students = load_records(STUDENTS_DAT, sizeof(Student), &scount);
    Result* results = load_records(RESULTS_DAT, sizeof(Result), &rcount);
    
    GtkTreeIter iter;
    for(int i=0; i<rcount; i++) {
        char sname[50] = "Unknown";
        if(students) {
            for(int j=0; j<scount; j++) {
                if(students[j].id == results[i].student_id) {
                    strcpy(sname, students[j].name);
                    break;
                }
            }
        }
        
        gtk_list_store_append(list_store, &iter);
        gtk_list_store_set(list_store, &iter, 
                           0, results[i].id, 
                           1, sname, 
                           2, results[i].course_id, 
                           3, results[i].sessional_marks, 
                           4, results[i].mid_marks, 
                           5, results[i].final_marks, 
                           6, results[i].total_marks, 
                           7, results[i].grade, -1);
    }
    
    if(students) free(students);
    if(results) free(results);
}

static void on_export_results_csv(GtkWidget *widget, gpointer data) {
    (void)widget; (void)data;
    FILE *f = fopen("student_results_report.csv", "w");
    if (!f) return;
    
    fprintf(f, "Res ID,Student Name,Course ID,Sessional,Mid,Final,Total,Grade\n");
    
    int scount=0, rcount=0;
    Student* students = load_records(STUDENTS_DAT, sizeof(Student), &scount);
    Result* results = load_records(RESULTS_DAT, sizeof(Result), &rcount);
    
    if(results) {
        for(int i=0; i<rcount; i++) {
            char sname[50] = "Unknown";
            if(students) {
                for(int j=0; j<scount; j++) {
                    if(students[j].id == results[i].student_id) {
                        strcpy(sname, students[j].name);
                        break;
                    }
                }
            }
            fprintf(f, "%d,%s,%d,%d,%d,%d,%d,%s\n",
                    results[i].id, sname, results[i].course_id,
                    results[i].sessional_marks, results[i].mid_marks, results[i].final_marks,
                    results[i].total_marks, results[i].grade);
        }
        free(results);
    }
    if(students) free(students);
    fclose(f);
    
    GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(main_window),
                                               GTK_DIALOG_DESTROY_WITH_PARENT,
                                               GTK_MESSAGE_INFO,
                                               GTK_BUTTONS_CLOSE,
                                               "Results Report Exported to student_results_report.csv successfully!");
    gtk_dialog_run(GTK_DIALOG(dialog));
    gtk_widget_destroy(dialog);
}

GtkWidget* create_admin_results_report_view() {
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 20);
    gtk_container_set_border_width(GTK_CONTAINER(box), 30);
    
    GtkWidget *title = gtk_label_new("Global Academic Reports");
    GtkStyleContext *context = gtk_widget_get_style_context(title);
    gtk_style_context_add_class(context, "title-label");
    gtk_widget_set_halign(title, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(box), title, FALSE, FALSE, 0);

    GtkWidget *action_card = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 15);
    context = gtk_widget_get_style_context(action_card);
    gtk_style_context_add_class(context, "card");
    
    GtkWidget *btn_refresh = create_button("Refresh Report Data", "success-btn");
    g_signal_connect(btn_refresh, "clicked", G_CALLBACK(refresh_reports_list), NULL);
    
    GtkWidget *btn_export = create_button("Export Global CSV", "success-btn");
    g_signal_connect(btn_export, "clicked", G_CALLBACK(on_export_results_csv), NULL);

    gtk_box_pack_start(GTK_BOX(action_card), btn_refresh, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(action_card), btn_export, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(box), action_card, FALSE, FALSE, 0);

    list_store = gtk_list_store_new(8, G_TYPE_INT, G_TYPE_STRING, G_TYPE_INT, G_TYPE_INT, G_TYPE_INT, G_TYPE_INT, G_TYPE_INT, G_TYPE_STRING);
    tree_view = gtk_tree_view_new_with_model(GTK_TREE_MODEL(list_store));
    g_object_unref(list_store);

    GtkCellRenderer *renderer = gtk_cell_renderer_text_new();
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree_view), gtk_tree_view_column_new_with_attributes("ID", renderer, "text", 0, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree_view), gtk_tree_view_column_new_with_attributes("Student Name", renderer, "text", 1, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree_view), gtk_tree_view_column_new_with_attributes("Course ID", renderer, "text", 2, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree_view), gtk_tree_view_column_new_with_attributes("Sessional", renderer, "text", 3, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree_view), gtk_tree_view_column_new_with_attributes("Mid", renderer, "text", 4, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree_view), gtk_tree_view_column_new_with_attributes("Final", renderer, "text", 5, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree_view), gtk_tree_view_column_new_with_attributes("Total", renderer, "text", 6, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree_view), gtk_tree_view_column_new_with_attributes("Grade", renderer, "text", 7, NULL));

    GtkWidget *scroll = gtk_scrolled_window_new(NULL, NULL);
    gtk_container_add(GTK_CONTAINER(scroll), tree_view);
    gtk_box_pack_start(GTK_BOX(box), scroll, TRUE, TRUE, 0);
    
    refresh_reports_list();
    return box;
}
