#include <gtk/gtk.h>
#include <string.h>
#include <stdlib.h>
#include "gui.h"

#ifdef _WIN32
#include <windows.h>
#endif

GtkWidget* create_button(const char* label, const char* css_class) {
    GtkWidget *btn = gtk_button_new_with_label(label);
    if(css_class) {
        GtkStyleContext *context = gtk_widget_get_style_context(btn);
        gtk_style_context_add_class(context, css_class);
    }
    return btn;
}


void on_open_file(GtkWidget *widget, gpointer data) {
    (void)widget;
    GtkWidget *tree = (GtkWidget*)data;
    GtkTreeSelection *sel = gtk_tree_view_get_selection(GTK_TREE_VIEW(tree));
    GtkTreeIter iter;
    GtkTreeModel *model;

    if (!gtk_tree_selection_get_selected(sel, &model, &iter)) {
        GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(main_window),
            GTK_DIALOG_DESTROY_WITH_PARENT, GTK_MESSAGE_WARNING,
            GTK_BUTTONS_CLOSE, "Please select a row first.");
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
        return;
    }

    int n_cols = gtk_tree_model_get_n_columns(model);
    char *file_path = NULL;

   
    for (int c = n_cols - 1; c >= 0; c--) {
        GType col_type = gtk_tree_model_get_column_type(model, c);
        if (col_type != G_TYPE_STRING) continue;

        char *val = NULL;
        gtk_tree_model_get(model, &iter, c, &val, -1);
        if (val && strlen(val) > 3 &&
            (strchr(val, '\\') || strchr(val, '/') || strchr(val, ':')) &&
            strcmp(val, "No File") != 0 &&
            strcmp(val, "Present") != 0 &&
            strcmp(val, "Absent") != 0 &&
            strcmp(val, "Pending") != 0 &&
            strcmp(val, "Marked") != 0 &&
            strcmp(val, "Paid") != 0) {
            file_path = val;
            break;
        }
        if (val) g_free(val);
    }

    if (file_path && strlen(file_path) > 0) {
#ifdef _WIN32
        
        HINSTANCE result = ShellExecuteA(NULL, "open", file_path, NULL, NULL, SW_SHOWNORMAL);
        if ((INT_PTR)result <= 32) {
            GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(main_window),
                GTK_DIALOG_DESTROY_WITH_PARENT, GTK_MESSAGE_ERROR,
                GTK_BUTTONS_CLOSE,
                "Could not open file:\n%s\n\nMake sure the file exists and you have the required application installed.", file_path);
            gtk_dialog_run(GTK_DIALOG(dialog));
            gtk_widget_destroy(dialog);
        }
#else
        char cmd[1024];
        snprintf(cmd, sizeof(cmd), "xdg-open \"%s\" &", file_path);
        system(cmd);
#endif
        g_free(file_path);
    } else {
        GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(main_window),
            GTK_DIALOG_DESTROY_WITH_PARENT, GTK_MESSAGE_WARNING,
            GTK_BUTTONS_CLOSE, "No file is associated with this record.\nPlease ensure a file was uploaded.");
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
    }
}
