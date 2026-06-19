#include <gtk/gtk.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "gui.h"
#include "data.h"

static GtkWidget *tree_view;
static GtkListStore *list_store;
static GtkWidget *entry_name;
static GtkWidget *entry_dept_id;
static GtkWidget *entry_salary;
static GtkWidget *entry_search;

static int string_contains_nocase(const char *haystack, const char *needle) {
    if(!needle || !haystack) return 0;
    if(!*needle) return 1;
    char h[256], n[256];
    strncpy(h, haystack, 255); h[255] = 0;
    strncpy(n, needle, 255); n[255] = 0;
    for(int i=0; h[i]; i++) h[i] = tolower(h[i]);
    for(int i=0; n[i]; i++) n[i] = tolower(n[i]);
    return strstr(h, n) != NULL;
}

static void refresh_teacher_list() {
    gtk_list_store_clear(list_store);
    
    int count = 0;
    Teacher* teachers = load_records(TEACHERS_DAT, sizeof(Teacher), &count);
    GtkTreeIter iter;
    
    const char *search_text = "";
    if (entry_search) {
        search_text = gtk_entry_get_text(GTK_ENTRY(entry_search));
    }
    
    for(int i = 0; i < count; i++) {
        if (strlen(search_text) == 0 || string_contains_nocase(teachers[i].name, search_text)) {
            char sal_str[32];
            sprintf(sal_str, "%.2f", teachers[i].base_salary);
            gtk_list_store_append(list_store, &iter);
            gtk_list_store_set(list_store, &iter,
                               0, teachers[i].id,
                               1, teachers[i].name,
                               2, teachers[i].department_id,
                               3, sal_str,
                               -1);
        }
    }
    if(teachers) free(teachers);
}

static void on_add_teacher(GtkWidget *widget, gpointer data) {
    (void)widget; (void)data;
    const char *name = gtk_entry_get_text(GTK_ENTRY(entry_name));
    int dept_id = atoi(gtk_entry_get_text(GTK_ENTRY(entry_dept_id)));
    double salary = atof(gtk_entry_get_text(GTK_ENTRY(entry_salary)));
    
    if(strlen(name) > 0) {
        Teacher t = {0, 0, "", dept_id, salary};
        strcpy(t.name, name);
        save_record(TEACHERS_DAT, &t, sizeof(Teacher));
        
        char username[MAX_USERNAME];
        strcpy(username, name);
        for(int i = 0; username[i]; i++) {
            if(username[i] == ' ') username[i] = '_';
            else username[i] = tolower(username[i]);
        }

        User u = {0, "", "teacher123", 2};
        strncpy(u.username, username, MAX_USERNAME - 1);
        int uid = get_next_id(USERS_DAT, sizeof(User));
        save_record(USERS_DAT, &u, sizeof(User));
        t.user_id = uid;
        
        update_record(TEACHERS_DAT, t.id, &t, sizeof(Teacher));
        
        refresh_teacher_list();
        
        gchar *msg = g_strdup_printf("Teacher Added Successfully!\n\nLogin Credentials:\nUsername: %s\nPassword: %s", u.username, u.password);
        GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(main_window),
                                                   GTK_DIALOG_DESTROY_WITH_PARENT,
                                                   GTK_MESSAGE_INFO,
                                                   GTK_BUTTONS_CLOSE,
                                                   "%s", msg);
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
        g_free(msg);

        gtk_entry_set_text(GTK_ENTRY(entry_name), "");
        gtk_entry_set_text(GTK_ENTRY(entry_dept_id), "");
        gtk_entry_set_text(GTK_ENTRY(entry_salary), "");
    }
}

static void on_delete_teacher(GtkWidget *widget, gpointer data) {
    (void)widget; (void)data;
    GtkTreeSelection *selection = gtk_tree_view_get_selection(GTK_TREE_VIEW(tree_view));
    GtkTreeModel *model;
    GtkTreeIter iter;

    if (gtk_tree_selection_get_selected(selection, &model, &iter)) {
        int id;
        gtk_tree_model_get(model, &iter, 0, &id, -1);
        delete_record(TEACHERS_DAT, id, sizeof(Teacher));
        refresh_teacher_list();
    }
}

static void on_edit_teacher(GtkWidget *widget, gpointer data) {
    (void)widget; (void)data;
    GtkTreeSelection *selection = gtk_tree_view_get_selection(GTK_TREE_VIEW(tree_view));
    GtkTreeModel *model; GtkTreeIter iter;
    if (gtk_tree_selection_get_selected(selection, &model, &iter)) {
        int id; gtk_tree_model_get(model, &iter, 0, &id, -1);
        const char *new_name = gtk_entry_get_text(GTK_ENTRY(entry_name));
        int new_dept = atoi(gtk_entry_get_text(GTK_ENTRY(entry_dept_id)));
        double new_salary = atof(gtk_entry_get_text(GTK_ENTRY(entry_salary)));
        
        if(strlen(new_name) > 0) {
            Teacher *t = find_record_by_id(TEACHERS_DAT, sizeof(Teacher), id);
            if(t) {
                strcpy(t->name, new_name);
                t->department_id = new_dept;
                t->base_salary = new_salary;
                update_record(TEACHERS_DAT, id, t, sizeof(Teacher));
                free(t);
                refresh_teacher_list();
                gtk_entry_set_text(GTK_ENTRY(entry_name), "");
                gtk_entry_set_text(GTK_ENTRY(entry_dept_id), "");
                gtk_entry_set_text(GTK_ENTRY(entry_salary), "");
            }
        }
    }
}

static void on_export_teachers_csv(GtkWidget *widget, gpointer data) {
    (void)widget; (void)data;
    FILE *f = fopen("teachers_report.csv", "w");
    if (!f) return;
    
    fprintf(f, "ID,Name,Department ID,Salary\n");
    
    int count = 0;
    Teacher* teachers = load_records(TEACHERS_DAT, sizeof(Teacher), &count);
    if(teachers) {
        for(int i=0; i<count; i++) {
            fprintf(f, "%d,%s,%d,%.2f\n",
                    teachers[i].id, teachers[i].name, teachers[i].department_id,
                    teachers[i].base_salary);
        }
        free(teachers);
    }
    fclose(f);
    
    GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(main_window),
                                               GTK_DIALOG_DESTROY_WITH_PARENT,
                                               GTK_MESSAGE_INFO,
                                               GTK_BUTTONS_CLOSE,
                                               "Teachers Report Exported to teachers_report.csv successfully!");
    gtk_dialog_run(GTK_DIALOG(dialog));
    gtk_widget_destroy(dialog);
}

GtkWidget* create_admin_teachers_view() {
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 20);
    gtk_container_set_border_width(GTK_CONTAINER(box), 30);
    
    GtkWidget *title = gtk_label_new("Teacher Management");
    GtkStyleContext *context = gtk_widget_get_style_context(title);
    gtk_style_context_add_class(context, "title-label");
    gtk_widget_set_halign(title, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(box), title, FALSE, FALSE, 0);

    
    GtkWidget *filter_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 15);
    entry_search = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry_search), " Search Teachers...");
    gtk_widget_set_size_request(entry_search, 300, -1);
    g_signal_connect(entry_search, "changed", G_CALLBACK(refresh_teacher_list), NULL);
    
    GtkWidget *btn_export = create_button("Export CSV", "success-btn");
    g_signal_connect(btn_export, "clicked", G_CALLBACK(on_export_teachers_csv), NULL);

    gtk_box_pack_start(GTK_BOX(filter_box), entry_search, FALSE, FALSE, 0);
    gtk_box_pack_end(GTK_BOX(filter_box), btn_export, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(box), filter_box, FALSE, FALSE, 0);

    
    GtkWidget *form_card = gtk_box_new(GTK_ORIENTATION_VERTICAL, 15);
    context = gtk_widget_get_style_context(form_card);
    gtk_style_context_add_class(context, "card");
    
    GtkWidget *form_title = gtk_label_new("Add or Edit Teacher");
    gtk_widget_set_halign(form_title, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(form_card), form_title, FALSE, FALSE, 0);
    
    GtkWidget *input_row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    entry_name = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry_name), "Full Name");
    entry_dept_id = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry_dept_id), "Dept ID");
    entry_salary = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry_salary), "Base Salary");
    
    gtk_box_pack_start(GTK_BOX(input_row), entry_name, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(input_row), entry_dept_id, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(input_row), entry_salary, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(form_card), input_row, FALSE, FALSE, 0);
    
    GtkWidget *btn_row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    GtkWidget *btn_add = create_button("Add Teacher", "success-btn");
    g_signal_connect(btn_add, "clicked", G_CALLBACK(on_add_teacher), NULL);
    
    GtkWidget *btn_edit = create_button("Update Selected", "success-btn");
    g_signal_connect(btn_edit, "clicked", G_CALLBACK(on_edit_teacher), NULL);
    
    GtkWidget *btn_del = create_button("Remove Teacher", "danger-btn");
    g_signal_connect(btn_del, "clicked", G_CALLBACK(on_delete_teacher), NULL);

    gtk_box_pack_start(GTK_BOX(btn_row), btn_add, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(btn_row), btn_edit, FALSE, FALSE, 0);
    gtk_box_pack_end(GTK_BOX(btn_row), btn_del, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(form_card), btn_row, FALSE, FALSE, 0);
    
    gtk_box_pack_start(GTK_BOX(box), form_card, FALSE, FALSE, 0);

   
    list_store = gtk_list_store_new(4, G_TYPE_INT, G_TYPE_STRING, G_TYPE_INT, G_TYPE_STRING);
    tree_view = gtk_tree_view_new_with_model(GTK_TREE_MODEL(list_store));
    g_object_unref(list_store);

    GtkCellRenderer *renderer;
    GtkTreeViewColumn *column;

    renderer = gtk_cell_renderer_text_new();
    column = gtk_tree_view_column_new_with_attributes("ID", renderer, "text", 0, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree_view), column);

    renderer = gtk_cell_renderer_text_new();
    column = gtk_tree_view_column_new_with_attributes("Name", renderer, "text", 1, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree_view), column);

    renderer = gtk_cell_renderer_text_new();
    column = gtk_tree_view_column_new_with_attributes("Dept ID", renderer, "text", 2, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree_view), column);

    renderer = gtk_cell_renderer_text_new();
    column = gtk_tree_view_column_new_with_attributes("Salary", renderer, "text", 3, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree_view), column);

    GtkWidget *scroll = gtk_scrolled_window_new(NULL, NULL);
    gtk_container_add(GTK_CONTAINER(scroll), tree_view);
    gtk_box_pack_start(GTK_BOX(box), scroll, TRUE, TRUE, 0);
    
    refresh_teacher_list();

    return box;
}
