#include <gtk/gtk.h>
#include <string.h>
#include <stdlib.h>
#include "gui.h"
#include "data.h"

static GtkWidget *tree_view;
static GtkListStore *list_store;

static void refresh_student_fees() {
    gtk_list_store_clear(list_store);
    
    int active_student_id = -1;
    int s_count = 0;
    Student* sts = load_records(STUDENTS_DAT, sizeof(Student), &s_count);
    if(sts) {
        for(int i=0; i<s_count; i++) {
            if(sts[i].user_id == current_user.id) {
                active_student_id = sts[i].id;
                break;
            }
        }
        free(sts);
    }
    
    if(active_student_id == -1) {
        GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(main_window),
                                                   GTK_DIALOG_DESTROY_WITH_PARENT,
                                                   GTK_MESSAGE_ERROR,
                                                   GTK_BUTTONS_CLOSE,
                                                   "Student Record Not Found for Login ID: %d", current_user.id);
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
        return;
    }

    int f_count = 0;
    Fee* fees = load_records(FEES_DAT, sizeof(Fee), &f_count);
    GtkTreeIter iter;
    
    if(fees) {
        for(int i=0; i<f_count; i++) {
            if(fees[i].student_id == active_student_id) {
                char base[32], disc[32], net[32], paid[32], status[32];
                sprintf(base, "%.2f", fees[i].base_fee);
                sprintf(disc, "%.2f", fees[i].discount);
                sprintf(net, "%.2f", fees[i].net_fee);
                sprintf(paid, "%.2f", fees[i].amount_paid);
                
                if(fees[i].amount_paid >= fees[i].net_fee) strcpy(status, "Fully Paid");
                else if(fees[i].amount_paid > 0) strcpy(status, "Partially Paid");
                else strcpy(status, "Unpaid");

                gtk_list_store_append(list_store, &iter);
                gtk_list_store_set(list_store, &iter, 
                                   0, fees[i].id, 
                                   1, base, 
                                   2, disc, 
                                   3, net, 
                                   4, fees[i].installments, 
                                   5, paid, 
                                   6, status, -1);
            }
        }
        free(fees);
    }
}

static void on_pay_installment(GtkWidget *widget, gpointer data) {
    (void)widget; (void)data;
    GtkTreeSelection *selection = gtk_tree_view_get_selection(GTK_TREE_VIEW(tree_view));
    GtkTreeIter iter;
    GtkTreeModel *model;

    if (gtk_tree_selection_get_selected(selection, &model, &iter)) {
        int fee_id;
        gtk_tree_model_get(model, &iter, 0, &fee_id, -1);

        int f_count = 0;
        Fee* fees = load_records(FEES_DAT, sizeof(Fee), &f_count);
        if(fees) {
            for(int i=0; i<f_count; i++) {
                if(fees[i].id == fee_id) {
                    if(fees[i].amount_paid < fees[i].net_fee) {
                        double inst_amount = fees[i].net_fee / fees[i].installments;
                        fees[i].amount_paid += inst_amount;
                        if(fees[i].amount_paid > fees[i].net_fee) fees[i].amount_paid = fees[i].net_fee;
                        
                        update_record(FEES_DAT, fee_id, &fees[i], sizeof(Fee));
                        
                        GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(main_window),
                                                                   GTK_DIALOG_DESTROY_WITH_PARENT,
                                                                   GTK_MESSAGE_INFO,
                                                                   GTK_BUTTONS_CLOSE,
                                                                   "Payment of %.2f successfully processed!", inst_amount);
                        gtk_dialog_run(GTK_DIALOG(dialog));
                        gtk_widget_destroy(dialog);
                    } else {
                        GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(main_window),
                                                                   GTK_DIALOG_DESTROY_WITH_PARENT,
                                                                   GTK_MESSAGE_WARNING,
                                                                   GTK_BUTTONS_CLOSE,
                                                                   "This voucher is already fully paid!");
                        gtk_dialog_run(GTK_DIALOG(dialog));
                        gtk_widget_destroy(dialog);
                    }
                    break;
                }
            }
            free(fees);
        }
        refresh_student_fees();
    }
}

GtkWidget* create_student_finance_view() {
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 20);
    gtk_container_set_border_width(GTK_CONTAINER(box), 30);
    
    GtkWidget *title = gtk_label_new("My Fees & Dues");
    GtkStyleContext *context = gtk_widget_get_style_context(title);
    gtk_style_context_add_class(context, "title-label");
    gtk_widget_set_halign(title, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(box), title, FALSE, FALSE, 0);

    GtkWidget *action_card = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 15);
    context = gtk_widget_get_style_context(action_card);
    gtk_style_context_add_class(context, "card");
    
    GtkWidget *btn_pay = create_button("Pay Next Installment", "success-btn");
    g_signal_connect(btn_pay, "clicked", G_CALLBACK(on_pay_installment), NULL);
    
    GtkWidget *btn_refresh = create_button("Refresh My Dues", "success-btn");
    g_signal_connect(btn_refresh, "clicked", G_CALLBACK(refresh_student_fees), NULL);

    gtk_box_pack_start(GTK_BOX(action_card), btn_pay, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(action_card), btn_refresh, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(box), action_card, FALSE, FALSE, 0);

    list_store = gtk_list_store_new(7, G_TYPE_INT, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_INT, G_TYPE_STRING, G_TYPE_STRING);
    tree_view = gtk_tree_view_new_with_model(GTK_TREE_MODEL(list_store));
    g_object_unref(list_store);

    GtkCellRenderer *renderer = gtk_cell_renderer_text_new();
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree_view), gtk_tree_view_column_new_with_attributes("Voucher ID", renderer, "text", 0, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree_view), gtk_tree_view_column_new_with_attributes("Base Fee", renderer, "text", 1, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree_view), gtk_tree_view_column_new_with_attributes("Scholarship", renderer, "text", 2, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree_view), gtk_tree_view_column_new_with_attributes("Final Payable", renderer, "text", 3, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree_view), gtk_tree_view_column_new_with_attributes("Installments", renderer, "text", 4, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree_view), gtk_tree_view_column_new_with_attributes("Amount Paid", renderer, "text", 5, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree_view), gtk_tree_view_column_new_with_attributes("Status", renderer, "text", 6, NULL));

    GtkWidget *scroll = gtk_scrolled_window_new(NULL, NULL);
    gtk_container_add(GTK_CONTAINER(scroll), tree_view);
    gtk_box_pack_start(GTK_BOX(box), scroll, TRUE, TRUE, 0);
    
    refresh_student_fees();
    return box;
}
