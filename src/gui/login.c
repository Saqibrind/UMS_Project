#include <gtk/gtk.h>
#include <string.h>
#include <ctype.h>
#include "gui.h"
#include "data.h"



static GtkWidget *username_entry;
static GtkWidget *password_entry;
static GtkWidget *role_combo;


static void on_login_clicked(GtkWidget *widget, gpointer data) {
    (void)widget; (void)data;
    const char *username = gtk_entry_get_text(GTK_ENTRY(username_entry));
    const char *password = gtk_entry_get_text(GTK_ENTRY(password_entry));
    
    if (strlen(username) == 0 || strlen(password) == 0) {
        GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(main_window),
                                                   GTK_DIALOG_DESTROY_WITH_PARENT,
                                                   GTK_MESSAGE_WARNING,
                                                   GTK_BUTTONS_CLOSE,
                                                   "Username and Password cannot be empty!");
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
        return;
    }

    int selected_role = gtk_combo_box_get_active(GTK_COMBO_BOX(role_combo)) + 1;
    
    int count = 0;
    User* users = load_records(USERS_DAT, sizeof(User), &count);
    
    int login_success = 0;
    for(int i = 0; i < count; i++) {
        
        char db_user[MAX_USERNAME], input_user[MAX_USERNAME];
        strncpy(db_user, users[i].username, MAX_USERNAME - 1); db_user[MAX_USERNAME-1] = 0;
        strncpy(input_user, username, MAX_USERNAME - 1); input_user[MAX_USERNAME-1] = 0;
        
        for(int j=0; db_user[j]; j++) db_user[j] = tolower(db_user[j]);
        for(int j=0; input_user[j]; j++) input_user[j] = tolower(input_user[j]);

        if(users[i].role == selected_role && strcmp(db_user, input_user) == 0 && strcmp(users[i].password, password) == 0) {
            current_user = users[i];
            login_success = 1;
            break;
        }
    }
    
    if(login_success) {
        if(current_user.role == 1) {
            show_admin_dashboard();
        } else if(current_user.role == 2) {
            show_teacher_dashboard();
        } else if(current_user.role == 3) {
            show_student_dashboard();
        }
        gtk_entry_set_text(GTK_ENTRY(username_entry), "");
        gtk_entry_set_text(GTK_ENTRY(password_entry), "");
    } else {
        gchar *detailed_error = g_strdup_printf("Invalid Credentials!\n\n[Debug Info]\nDB Count: %d\nDB First Username: '%s'\nDB First Password: '%s'\nTyped Input Username: '%s'\nTyped Input Password: '%s'",
                         count,
                         count > 0 ? users[0].username : "NULL",
                         count > 0 ? users[0].password : "NULL",
                         username, password);
        GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(main_window),
                                                   GTK_DIALOG_DESTROY_WITH_PARENT,
                                                   GTK_MESSAGE_ERROR,
                                                   GTK_BUTTONS_CLOSE,
                                                   "%s", detailed_error);
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
        g_free(detailed_error);
    }
    
    if(users) free(users);
}

static void on_show_password_toggled(GtkToggleButton *togglebutton, gpointer user_data) {
    (void)user_data;
    gboolean visible = gtk_toggle_button_get_active(togglebutton);
    gtk_entry_set_visibility(GTK_ENTRY(password_entry), visible);
}

void show_login_screen() {
  
    GtkWidget *existing = gtk_stack_get_child_by_name(GTK_STACK(main_stack), "login");
    if(existing) {
        gtk_stack_set_visible_child_name(GTK_STACK(main_stack), "login");
        return;
    }

    GtkWidget *login_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 15);
    gtk_widget_set_halign(login_box, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(login_box, GTK_ALIGN_CENTER);
    
    GtkStyleContext *context = gtk_widget_get_style_context(login_box);
    gtk_style_context_add_class(context, "login-box");

    GtkWidget *title = gtk_label_new("University Management System");
    context = gtk_widget_get_style_context(title);
    gtk_style_context_add_class(context, "title-label");
    gtk_box_pack_start(GTK_BOX(login_box), title, FALSE, FALSE, 0);

    username_entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(username_entry), "Username");
    gtk_widget_set_size_request(username_entry, 300, 45);
    gtk_box_pack_start(GTK_BOX(login_box), username_entry, FALSE, FALSE, 0);

    password_entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(password_entry), "Password");
    gtk_entry_set_visibility(GTK_ENTRY(password_entry), FALSE);
    gtk_widget_set_size_request(password_entry, 300, 45);
    gtk_box_pack_start(GTK_BOX(login_box), password_entry, FALSE, FALSE, 0);

    role_combo = gtk_combo_box_text_new();
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(role_combo), "Admin");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(role_combo), "Teacher");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(role_combo), "Student");
    gtk_combo_box_set_active(GTK_COMBO_BOX(role_combo), 0);
    gtk_widget_set_size_request(role_combo, 300, 45);
    gtk_box_pack_start(GTK_BOX(login_box), role_combo, FALSE, FALSE, 0);

    GtkWidget *show_pass_cb = gtk_check_button_new_with_label("Show Password");
    g_signal_connect(show_pass_cb, "toggled", G_CALLBACK(on_show_password_toggled), NULL);
    gtk_box_pack_start(GTK_BOX(login_box), show_pass_cb, FALSE, FALSE, 0);

    GtkWidget *btn_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    gtk_widget_set_halign(btn_box, GTK_ALIGN_CENTER);

    GtkWidget *login_btn = create_button("Log In", "success-btn");
    gtk_widget_set_size_request(login_btn, 145, 45);
    g_signal_connect(login_btn, "clicked", G_CALLBACK(on_login_clicked), NULL);
    gtk_box_pack_start(GTK_BOX(btn_box), login_btn, FALSE, FALSE, 0);

    GtkWidget *exit_btn = create_button("Exit", "danger-btn");
    gtk_widget_set_size_request(exit_btn, 145, 45);
    g_signal_connect(exit_btn, "clicked", G_CALLBACK(gtk_main_quit), NULL);
    gtk_box_pack_start(GTK_BOX(btn_box), exit_btn, FALSE, FALSE, 0);

    gtk_box_pack_start(GTK_BOX(login_box), btn_box, FALSE, FALSE, 0);

    gtk_stack_add_named(GTK_STACK(main_stack), login_box, "login");
    gtk_stack_set_visible_child_name(GTK_STACK(main_stack), "login");
}
