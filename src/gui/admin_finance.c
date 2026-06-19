#include <gtk/gtk.h>
#include <string.h>
#include <stdlib.h>
#include "gui.h"
#include "data.h"

static GtkWidget *entry_stu_id;
static GtkWidget *entry_base_fee;
static GtkWidget *entry_installments;
static GtkListStore *fee_store;
static GtkWidget *fee_tree;

static void refresh_fees() {
    gtk_list_store_clear(fee_store);
    int count = 0;
    Fee* fees = load_records(FEES_DAT, sizeof(Fee), &count);
    GtkTreeIter iter;
    for(int i=0; i<count; i++) {
        char base[32], disc[32], net[32], paid[32], status[32];
        sprintf(base, "%.2f", fees[i].base_fee);
        sprintf(disc, "%.2f", fees[i].discount);
        sprintf(net, "%.2f", fees[i].net_fee);
        sprintf(paid, "%.2f", fees[i].amount_paid);

        if(fees[i].amount_paid >= fees[i].net_fee) strcpy(status, "Fully Paid");
        else if(fees[i].amount_paid > 0) strcpy(status, "Partial");
        else strcpy(status, "Unpaid");

        char student_name[MAX_NAME] = "Unknown";
        Student *s = find_record_by_id(STUDENTS_DAT, sizeof(Student), fees[i].student_id);
        if(s) { strcpy(student_name, s->name); free(s); }

        gtk_list_store_append(fee_store, &iter);
        gtk_list_store_set(fee_store, &iter, 
                           0, fees[i].id, 1, student_name, 
                           2, base, 3, disc, 
                           4, net, 5, fees[i].installments, 
                           6, paid, 7, status, -1);
    }
    if(fees) free(fees);
}

static void on_issue_fee(GtkWidget *widget, gpointer data) {
    (void)widget; (void)data;
    int sid = atoi(gtk_entry_get_text(GTK_ENTRY(entry_stu_id)));
    double base = atof(gtk_entry_get_text(GTK_ENTRY(entry_base_fee)));
    int inst = atoi(gtk_entry_get_text(GTK_ENTRY(entry_installments)));
    
    if(inst > 3) inst = 3;
    if(inst < 1) inst = 1;
    
    if(sid > 0 && base > 0) {
        Student *stu = find_record_by_id(STUDENTS_DAT, sizeof(Student), sid);
        double discount = 0.0;
        
        if(stu) {
            double cgpa = stu->cgpa;
            if(cgpa >= 4.0) {
                discount = base * 0.90; 
            } else if(cgpa >= 3.8) {
                discount = base * 0.50; 
            } else if(cgpa >= 3.5) {
                discount = base * 0.30; 
            }
            free(stu);
        }
        
        Fee f;
        memset(&f, 0, sizeof(Fee));
        f.student_id = sid;
        f.base_fee = base;
        f.discount = discount;
        f.net_fee = base - discount;
        f.installments = inst;
        f.amount_paid = 0.0;
        
        save_record(FEES_DAT, &f, sizeof(Fee));
        refresh_fees();
        
        
        char msg[256];
        int perc = (int)((discount / base) * 100);
        sprintf(msg, "Voucher Generated Successfully!\n\nStudent ID: %d\nOriginal Fee: %.2f\nScholarship (%d%%): -%.2f\n------------------------\nTotal Payable: %.2f", 
                sid, base, perc, discount, f.net_fee);
        
        GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(main_window),
                                                   GTK_DIALOG_DESTROY_WITH_PARENT,
                                                   GTK_MESSAGE_INFO,
                                                   GTK_BUTTONS_CLOSE,
                                                   "%s", msg);
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);

        gtk_entry_set_text(GTK_ENTRY(entry_stu_id), "");
        gtk_entry_set_text(GTK_ENTRY(entry_base_fee), "");
        gtk_entry_set_text(GTK_ENTRY(entry_installments), "");
    }
}

static void on_export_finance_csv(GtkWidget *widget, gpointer data) {
    (void)widget; (void)data;
    FILE *f = fopen("finance_report.csv", "w");
    if (!f) return;
    
    fprintf(f, "Fee ID,Student ID,Base Fee,Discount,Net Due,Installments,Paid\n");
    
    int count = 0;
    Fee* fees = load_records(FEES_DAT, sizeof(Fee), &count);
    if(fees) {
        for(int i=0; i<count; i++) {
            fprintf(f, "%d,%d,%.2f,%.2f,%.2f,%d,%.2f\n",
                fees[i].id, fees[i].student_id, fees[i].base_fee, 
                fees[i].discount, fees[i].net_fee, fees[i].installments, fees[i].amount_paid);
        }
        free(fees);
    }
    fclose(f);
    
    GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(main_window),
                                               GTK_DIALOG_DESTROY_WITH_PARENT,
                                               GTK_MESSAGE_INFO,
                                               GTK_BUTTONS_CLOSE,
                                               "Finance Report Exported to finance_report.csv successfully!");
    gtk_dialog_run(GTK_DIALOG(dialog));
    gtk_widget_destroy(dialog);
}

GtkWidget* create_admin_finance_view() {
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 20);
    gtk_container_set_border_width(GTK_CONTAINER(box), 30);
    
    GtkWidget *title = gtk_label_new("Fees & Finance Management");
    GtkStyleContext *context = gtk_widget_get_style_context(title);
    gtk_style_context_add_class(context, "title-label");
    gtk_widget_set_halign(title, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(box), title, FALSE, FALSE, 0);

    
    GtkWidget *form_card = gtk_box_new(GTK_ORIENTATION_VERTICAL, 15);
    context = gtk_widget_get_style_context(form_card);
    gtk_style_context_add_class(context, "card");
    
    GtkWidget *form_title = gtk_label_new("Issue New Fee Voucher");
    gtk_widget_set_halign(form_title, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(form_card), form_title, FALSE, FALSE, 0);

    GtkWidget *input_row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    entry_stu_id = gtk_entry_new(); gtk_entry_set_placeholder_text(GTK_ENTRY(entry_stu_id), "Student ID");
    entry_base_fee = gtk_entry_new(); gtk_entry_set_placeholder_text(GTK_ENTRY(entry_base_fee), "Base Fee Amount");
    entry_installments = gtk_entry_new(); gtk_entry_set_placeholder_text(GTK_ENTRY(entry_installments), "Inst. (1-3)");
    
    gtk_box_pack_start(GTK_BOX(input_row), entry_stu_id, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(input_row), entry_base_fee, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(input_row), entry_installments, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(form_card), input_row, FALSE, FALSE, 0);

    GtkWidget *btn_row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    GtkWidget *btn = create_button("Generate Voucher", "success-btn");
    g_signal_connect(btn, "clicked", G_CALLBACK(on_issue_fee), NULL);
    
    GtkWidget *btn_export = create_button("Export Finance CSV", "success-btn");
    g_signal_connect(btn_export, "clicked", G_CALLBACK(on_export_finance_csv), NULL);
    
    gtk_box_pack_start(GTK_BOX(btn_row), btn, FALSE, FALSE, 0);
    gtk_box_pack_end(GTK_BOX(btn_row), btn_export, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(form_card), btn_row, FALSE, FALSE, 0);
    
    gtk_box_pack_start(GTK_BOX(box), form_card, FALSE, FALSE, 0);
    
    fee_store = gtk_list_store_new(8, G_TYPE_INT, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_INT, G_TYPE_STRING, G_TYPE_STRING);
    fee_tree = gtk_tree_view_new_with_model(GTK_TREE_MODEL(fee_store));
    g_object_unref(fee_store);
    
    GtkCellRenderer *rend = gtk_cell_renderer_text_new();
    gtk_tree_view_append_column(GTK_TREE_VIEW(fee_tree), gtk_tree_view_column_new_with_attributes("ID", rend, "text", 0, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(fee_tree), gtk_tree_view_column_new_with_attributes("Student Name", rend, "text", 1, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(fee_tree), gtk_tree_view_column_new_with_attributes("Base Fee", rend, "text", 2, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(fee_tree), gtk_tree_view_column_new_with_attributes("Scholarship", rend, "text", 3, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(fee_tree), gtk_tree_view_column_new_with_attributes("Net Due", rend, "text", 4, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(fee_tree), gtk_tree_view_column_new_with_attributes("Installments", rend, "text", 5, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(fee_tree), gtk_tree_view_column_new_with_attributes("Paid Amount", rend, "text", 6, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(fee_tree), gtk_tree_view_column_new_with_attributes("Payment Status", rend, "text", 7, NULL));

    GtkWidget *scroll = gtk_scrolled_window_new(NULL, NULL);
    gtk_container_add(GTK_CONTAINER(scroll), fee_tree);
    gtk_box_pack_start(GTK_BOX(box), scroll, TRUE, TRUE, 0);

    refresh_fees();
    return box;
}
