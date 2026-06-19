#include <gtk/gtk.h>
#include "gui.h"
#include "data.h"
#include <stdio.h>
#include <stdlib.h>

static GtkWidget *lbl_base, *lbl_days, *lbl_bonus, *lbl_total;

void refresh_teacher_salary_view() {
    int tid = -1;
    int t_count = 0;
    Teacher* ts = load_records(TEACHERS_DAT, sizeof(Teacher), &t_count);
    if(ts) {
        for(int i = 0; i < t_count; i++) {
            if(ts[i].user_id == current_user.id) { tid = ts[i].id; break; }
        }
        
        double base_salary = 0;
        if(tid != -1) {
             for(int i=0; i<t_count; i++) { if(ts[i].id == tid) { base_salary = ts[i].base_salary; break; } }
        }
        free(ts);

        int present_days = 0;
        int ta_count = 0;
        TeacherAttendance* tas = load_records(T_ATTENDANCE_DAT, sizeof(TeacherAttendance), &ta_count);
        if(tas) {
            for(int i = 0; i < ta_count; i++) {
                if(tas[i].teacher_id == tid && tas[i].present) present_days++;
            }
            free(tas);
        }

        double bonus = present_days * 500.0;
        double total = base_salary + bonus;

        char buf[64];
        sprintf(buf, "$%.2f", base_salary);
        gtk_label_set_text(GTK_LABEL(lbl_base), buf);
        
        sprintf(buf, "%d", present_days);
        gtk_label_set_text(GTK_LABEL(lbl_days), buf);
        
        sprintf(buf, "$%.2f", bonus);
        gtk_label_set_text(GTK_LABEL(lbl_bonus), buf);
        
        sprintf(buf, "$%.2f", total);
        gtk_label_set_text(GTK_LABEL(lbl_total), buf);
    }
}

GtkWidget* create_teacher_salary_view() {
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 20);
    gtk_container_set_border_width(GTK_CONTAINER(box), 40);

    GtkWidget *title = gtk_label_new("My Payroll & Salary Details");
    gtk_style_context_add_class(gtk_widget_get_style_context(title), "title-label");
    gtk_widget_set_halign(title, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(box), title, FALSE, FALSE, 0);

    GtkWidget *card = gtk_box_new(GTK_ORIENTATION_VERTICAL, 15);
    gtk_style_context_add_class(gtk_widget_get_style_context(card), "card");
    
    
    GtkWidget *formula = gtk_label_new("Calculation: Base Salary + (Present Days x $500 Bonus)");
    gtk_style_context_add_class(gtk_widget_get_style_context(formula), "info-label");
    gtk_box_pack_start(GTK_BOX(card), formula, FALSE, FALSE, 10);

  
    #define ADD_ROW(txt, var) { \
        GtkWidget *row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10); \
        GtkWidget *lbl = gtk_label_new(txt); \
        gtk_widget_set_size_request(lbl, 200, -1); \
        gtk_widget_set_halign(lbl, GTK_ALIGN_START); \
        var = gtk_label_new("-"); \
        gtk_style_context_add_class(gtk_widget_get_style_context(var), "bold-text"); \
        gtk_box_pack_start(GTK_BOX(row), lbl, FALSE, FALSE, 0); \
        gtk_box_pack_start(GTK_BOX(row), var, TRUE, TRUE, 0); \
        gtk_box_pack_start(GTK_BOX(card), row, FALSE, FALSE, 5); \
    }

    ADD_ROW("Base Monthly Salary:", lbl_base);
    ADD_ROW("Total Present Days:", lbl_days);
    ADD_ROW("Attendance Bonus ($500/day):", lbl_bonus);
    
    GtkWidget *sep = gtk_separator_new(GTK_ORIENTATION_HORIZONTAL);
    gtk_box_pack_start(GTK_BOX(card), sep, FALSE, FALSE, 10);
    
    ADD_ROW("Net Payable Amount:", lbl_total);

    gtk_box_pack_start(GTK_BOX(box), card, FALSE, FALSE, 0);
    
    GtkWidget *btn_refresh = create_button("Refresh Payroll Info", "success-btn");
    g_signal_connect(btn_refresh, "clicked", G_CALLBACK(refresh_teacher_salary_view), NULL);
    gtk_box_pack_start(GTK_BOX(box), btn_refresh, FALSE, FALSE, 0);

    refresh_teacher_salary_view();
    return box;
}
