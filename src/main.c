#include <gtk/gtk.h>
#include "gui.h"
#include "data.h"

GtkWidget *main_window;
GtkWidget *main_stack;
User current_user;
void load_css() {
    GtkCssProvider *provider = gtk_css_provider_new();
    gtk_css_provider_load_from_path(provider, "assets/style.css", NULL);
    
    GdkScreen *screen = gdk_screen_get_default();
    gtk_style_context_add_provider_for_screen(screen, 
        GTK_STYLE_PROVIDER(provider), 
        GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    g_object_unref(provider);
}

int main(int argc, char *argv[]) {
    gtk_init(&argc, &argv);
    init_db();

   
    int user_count = 0;
    void *users = load_records(USERS_DAT, sizeof(User), &user_count);
    if (user_count == 0) {
        User default_admin;
        memset(&default_admin, 0, sizeof(User));
        default_admin.id = 0;
        strcpy(default_admin.username, "admin");
        strcpy(default_admin.password, "admin");
        default_admin.role = 1;
        save_record(USERS_DAT, &default_admin, sizeof(User));
    }
    if (users) free(users);

    load_css();

    main_window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(main_window), "University Management System");
    gtk_window_set_default_size(GTK_WINDOW(main_window), 1280, 720);
    gtk_window_set_position(GTK_WINDOW(main_window), GTK_WIN_POS_CENTER);
    g_signal_connect(main_window, "destroy", G_CALLBACK(gtk_main_quit), NULL);

    main_stack = gtk_stack_new();
    gtk_stack_set_transition_type(GTK_STACK(main_stack), GTK_STACK_TRANSITION_TYPE_CROSSFADE);
    gtk_container_add(GTK_CONTAINER(main_window), main_stack);

    show_login_screen(); 

    gtk_widget_show_all(main_window);
    
    gtk_main();

    return 0;
}
