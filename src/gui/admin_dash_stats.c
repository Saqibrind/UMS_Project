#include <gtk/gtk.h>
#include "gui.h"
#include "data.h"
#include <stdio.h>
#include <stdlib.h>

static GtkWidget *lbl_s_count, *lbl_t_count, *lbl_c_count, *lbl_revenue;

static GtkWidget* create_stat_card(const char* title, const char* initial_value, const char* color, GtkWidget** out_label) {
    GtkWidget *card = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_widget_set_size_request(card, 200, 150);
    GtkStyleContext *context = gtk_widget_get_style_context(card);
    gtk_style_context_add_class(context, "card");

    GtkWidget *lbl_title = gtk_label_new(title);
    gtk_style_context_add_class(gtk_widget_get_style_context(lbl_title), "text-muted");
    gtk_widget_set_halign(lbl_title, GTK_ALIGN_START);

    *out_label = gtk_label_new(NULL);
    char markup[256];
    sprintf(markup, "<span size='xx-large' weight='bold' color='%s'>%s</span>", color, initial_value);
    gtk_label_set_markup(GTK_LABEL(*out_label), markup);
    gtk_widget_set_halign(*out_label, GTK_ALIGN_START);
    gtk_widget_set_valign(*out_label, GTK_ALIGN_END);

    gtk_box_pack_start(GTK_BOX(card), lbl_title, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(card), *out_label, TRUE, TRUE, 0);

    return card;
}

void refresh_admin_dash_stats() {
    if (!lbl_s_count) return;

    int s_count = 0, t_count = 0, c_count = 0, f_count = 0;
    Student* sts = load_records(STUDENTS_DAT, sizeof(Student), &s_count); if(sts) free(sts);
    Teacher* ts = load_records(TEACHERS_DAT, sizeof(Teacher), &t_count); if(ts) free(ts);
    Course* cs = load_records(COURSES_DAT, sizeof(Course), &c_count); if(cs) free(cs);
    Fee* fees = load_records(FEES_DAT, sizeof(Fee), &f_count);
    double total_revenue = 0;
    if(fees) {
        for(int i=0; i<f_count; i++) total_revenue += fees[i].amount_paid;
        free(fees);
    }

    char markup[256];
    
    sprintf(markup, "<span size='xx-large' weight='bold' color='#4cc9f0'>%d</span>", s_count);
    gtk_label_set_markup(GTK_LABEL(lbl_s_count), markup);

    sprintf(markup, "<span size='xx-large' weight='bold' color='#4361ee'>%d</span>", t_count);
    gtk_label_set_markup(GTK_LABEL(lbl_t_count), markup);

    sprintf(markup, "<span size='xx-large' weight='bold' color='#7209b7'>%d</span>", c_count);
    gtk_label_set_markup(GTK_LABEL(lbl_c_count), markup);

    sprintf(markup, "<span size='xx-large' weight='bold' color='#4cc9f0'>$%.2f</span>", total_revenue);
    gtk_label_set_markup(GTK_LABEL(lbl_revenue), markup);
}

GtkWidget* create_admin_dash_stats_view() {
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 30);
    gtk_container_set_border_width(GTK_CONTAINER(box), 30);

    GtkWidget *header = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    GtkWidget *header_row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    
    GtkWidget *title = gtk_label_new("System Overview");
    gtk_style_context_add_class(gtk_widget_get_style_context(title), "title-label");
    gtk_widget_set_halign(title, GTK_ALIGN_START);
    
    GtkWidget *btn_refresh = gtk_button_new_from_icon_name("view-refresh-symbolic", GTK_ICON_SIZE_BUTTON);
    gtk_button_set_relief(GTK_BUTTON(btn_refresh), GTK_RELIEF_NONE);
    g_signal_connect(btn_refresh, "clicked", G_CALLBACK(refresh_admin_dash_stats), NULL);
    
    gtk_box_pack_start(GTK_BOX(header_row), title, TRUE, TRUE, 0);
    gtk_box_pack_end(GTK_BOX(header_row), btn_refresh, FALSE, FALSE, 0);

    GtkWidget *subtitle = gtk_label_new("Welcome back, Administrator. Here's what's happening today.");
    gtk_widget_set_halign(subtitle, GTK_ALIGN_START);
    
    gtk_box_pack_start(GTK_BOX(header), header_row, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(header), subtitle, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(box), header, FALSE, FALSE, 0);

    GtkWidget *grid = gtk_grid_new();
    gtk_grid_set_column_spacing(GTK_GRID(grid), 20);
    gtk_grid_set_row_spacing(GTK_GRID(grid), 20);

    gtk_grid_attach(GTK_GRID(grid), create_stat_card("Total Students", "0", "#4cc9f0", &lbl_s_count), 0, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), create_stat_card("Total Faculty", "0", "#4361ee", &lbl_t_count), 1, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), create_stat_card("Active Courses", "0", "#7209b7", &lbl_c_count), 2, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), create_stat_card("Total Revenue", "$0.00", "#4cc9f0", &lbl_revenue), 3, 0, 1, 1);

    gtk_box_pack_start(GTK_BOX(box), grid, FALSE, FALSE, 0);

    
    GtkWidget *activity_card = gtk_box_new(GTK_ORIENTATION_VERTICAL, 15);
    gtk_style_context_add_class(gtk_widget_get_style_context(activity_card), "card");
    GtkWidget *act_title = gtk_label_new("System Alerts & Notifications");
    gtk_widget_set_halign(act_title, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(activity_card), act_title, FALSE, FALSE, 0);

    const char* notifications[] = {
        "• New student registration request pending for CS Department.",
        "• Teacher attendance report for May 2026 is ready for review.",
        "• System backup completed successfully at 04:00 AM.",
        "• 5 students are eligible for high-GPA scholarships."
    };
    for(int i=0; i<4; i++) {
        GtkWidget *lbl = gtk_label_new(notifications[i]);
        gtk_widget_set_halign(lbl, GTK_ALIGN_START);
        gtk_box_pack_start(GTK_BOX(activity_card), lbl, FALSE, FALSE, 0);
    }
    gtk_box_pack_start(GTK_BOX(box), activity_card, TRUE, TRUE, 0);

    refresh_admin_dash_stats();
    return box;
}
