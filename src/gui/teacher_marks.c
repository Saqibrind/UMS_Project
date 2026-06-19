#include <gtk/gtk.h>
#include <string.h>
#include <stdlib.h>
#include "gui.h"
#include "data.h"

static GtkWidget *tree_view;
static GtkListStore *list_store;

static GtkWidget *entry_student_id;
static GtkWidget *entry_course_id;
static GtkWidget *entry_sessional;
static GtkWidget *entry_mid;
static GtkWidget *entry_final;

static void refresh_marks_list() {
    gtk_list_store_clear(list_store);
    
    int scount=0, rcount=0;
    Student* students = load_records(STUDENTS_DAT, sizeof(Student), &scount);
    Result* results = load_records(RESULTS_DAT, sizeof(Result), &rcount);
    
    int tid = -1;
    int t_count = 0;
    Teacher* ts_list = load_records(TEACHERS_DAT, sizeof(Teacher), &t_count);
    if(ts_list) {
        for(int i = 0; i < t_count; i++) {
            if(ts_list[i].user_id == current_user.id) { tid = ts_list[i].id; break; }
        }
        free(ts_list);
    }

    int c_count = 0;
    Course* cs_list = load_records(COURSES_DAT, sizeof(Course), &c_count);
    int teacher_courses[50]; int tc_count = 0;
    if(cs_list) {
        for(int i = 0; i < c_count; i++) {
            if(cs_list[i].teacher_id == tid) teacher_courses[tc_count++] = cs_list[i].id;
        }
        free(cs_list);
    }
    
    GtkTreeIter iter;
    for(int i=0; i<rcount; i++) {
        bool match = false;
        for(int j=0; j<tc_count; j++) { if(results[i].course_id == teacher_courses[j]) { match = true; break; } }
        if(!match) continue;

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
                           0, results[i].id, 1, sname, 2, results[i].course_id, 3, results[i].sessional_marks, 4, results[i].mid_marks, 5, results[i].final_marks, 6, results[i].total_marks, 7, results[i].grade, -1);
    }
    
    if(students) free(students);
    if(results) free(results);
}

static void calculate_cgpa(int student_id) {
    int count = 0;
    Result* results = load_records(RESULTS_DAT, sizeof(Result), &count);
    if(!results) return;
    
    double total_points = 0;
    int total_courses = 0;
    
    for(int i=0; i<count; i++) {
        if(results[i].student_id == student_id) {
            total_courses++;
            if(results[i].total_marks >= 80) total_points += 4.0;
            else if(results[i].total_marks >= 70) total_points += 3.0;
            else if(results[i].total_marks >= 60) total_points += 2.0;
            else if(results[i].total_marks >= 50) total_points += 1.0;
            else total_points += 0.0;
        }
    }
    free(results);
    
    double new_cgpa = total_courses > 0 ? (total_points / total_courses) : 0.0;
    
    Student* stu = find_record_by_id(STUDENTS_DAT, sizeof(Student), student_id);
    if(stu) {
        stu->cgpa = new_cgpa;
        update_record(STUDENTS_DAT, student_id, stu, sizeof(Student));
        free(stu);
    }
}

static void on_add_marks(GtkWidget *widget, gpointer data) {
    (void)widget; (void)data;
    int sid = atoi(gtk_entry_get_text(GTK_ENTRY(entry_student_id)));
    int cid = atoi(gtk_entry_get_text(GTK_ENTRY(entry_course_id)));
    int sess = atoi(gtk_entry_get_text(GTK_ENTRY(entry_sessional)));
    int mid = atoi(gtk_entry_get_text(GTK_ENTRY(entry_mid)));
    int fin = atoi(gtk_entry_get_text(GTK_ENTRY(entry_final)));
    
    if(sid > 0 && cid > 0) {
       
        int tid = -1;
        int t_count = 0;
        Teacher* ts_list = load_records(TEACHERS_DAT, sizeof(Teacher), &t_count);
        if(ts_list) {
            for(int i = 0; i < t_count; i++) {
                if(ts_list[i].user_id == current_user.id) { tid = ts_list[i].id; break; }
            }
            free(ts_list);
        }

        Course *c = find_record_by_id(COURSES_DAT, sizeof(Course), cid);
        if(!c || c->teacher_id != tid) {
            if(c) free(c);
            GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(main_window), GTK_DIALOG_DESTROY_WITH_PARENT, GTK_MESSAGE_ERROR, GTK_BUTTONS_CLOSE, "Error: You are not assigned to this course.");
            gtk_dialog_run(GTK_DIALOG(dialog));
            gtk_widget_destroy(dialog);
            return;
        }
        free(c);

        Result r;
        memset(&r, 0, sizeof(Result));
        r.student_id = sid;
        r.course_id = cid;
        r.sessional_marks = sess;
        r.mid_marks = mid;
        r.final_marks = fin;
        r.total_marks = sess + mid + fin;
        
        if(r.total_marks >= 80) strcpy(r.grade, "A");
        else if(r.total_marks >= 70) strcpy(r.grade, "B");
        else if(r.total_marks >= 60) strcpy(r.grade, "C");
        else if(r.total_marks >= 50) strcpy(r.grade, "D");
        else strcpy(r.grade, "F");
        
        save_record(RESULTS_DAT, &r, sizeof(Result));
        calculate_cgpa(sid);
        refresh_marks_list();
        
        gtk_entry_set_text(GTK_ENTRY(entry_student_id), "");
        gtk_entry_set_text(GTK_ENTRY(entry_course_id), "");
        gtk_entry_set_text(GTK_ENTRY(entry_sessional), "");
        gtk_entry_set_text(GTK_ENTRY(entry_mid), "");
        gtk_entry_set_text(GTK_ENTRY(entry_final), "");
    }
}

static void on_export_marks_csv(GtkWidget *widget, gpointer data) {
    (void)widget; (void)data;
    FILE *f = fopen("student_marks_report.csv", "w");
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
                                               "Marks Report Exported to student_marks_report.csv successfully!");
    gtk_dialog_run(GTK_DIALOG(dialog));
    gtk_widget_destroy(dialog);
}

GtkWidget* create_teacher_marks_view() {
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_container_set_border_width(GTK_CONTAINER(box), 20);
    
    GtkWidget *title = gtk_label_new("Upload Student Marks & CGPA Calculator");
    GtkStyleContext *context = gtk_widget_get_style_context(title);
    gtk_style_context_add_class(context, "title-label");
    gtk_widget_set_halign(title, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(box), title, FALSE, FALSE, 0);

    GtkWidget *form_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    entry_student_id = gtk_entry_new(); gtk_entry_set_placeholder_text(GTK_ENTRY(entry_student_id), "Student ID");
    entry_course_id = gtk_entry_new(); gtk_entry_set_placeholder_text(GTK_ENTRY(entry_course_id), "Course ID");
    entry_sessional = gtk_entry_new(); gtk_entry_set_placeholder_text(GTK_ENTRY(entry_sessional), "Sess(20)");
    entry_mid = gtk_entry_new(); gtk_entry_set_placeholder_text(GTK_ENTRY(entry_mid), "Mid(30)");
    entry_final = gtk_entry_new(); gtk_entry_set_placeholder_text(GTK_ENTRY(entry_final), "Fin(50)");

    gtk_box_pack_start(GTK_BOX(form_box), entry_student_id, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(form_box), entry_course_id, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(form_box), entry_sessional, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(form_box), entry_mid, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(form_box), entry_final, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(box), form_box, FALSE, FALSE, 5);

    GtkWidget *btn_row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    GtkWidget *btn_add = create_button("Submit Marks", "success-btn");
    g_signal_connect(btn_add, "clicked", G_CALLBACK(on_add_marks), NULL);
    GtkWidget *btn_export = create_button("Export CSV", "success-btn");
    g_signal_connect(btn_export, "clicked", G_CALLBACK(on_export_marks_csv), NULL);
    gtk_box_pack_start(GTK_BOX(btn_row), btn_add, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(btn_row), btn_export, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(box), btn_row, FALSE, FALSE, 5);

    list_store = gtk_list_store_new(8, G_TYPE_INT, G_TYPE_STRING, G_TYPE_INT, G_TYPE_INT, G_TYPE_INT, G_TYPE_INT, G_TYPE_INT, G_TYPE_STRING);
    tree_view = gtk_tree_view_new_with_model(GTK_TREE_MODEL(list_store));
    g_object_unref(list_store);

    GtkCellRenderer *renderer = gtk_cell_renderer_text_new();
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree_view), gtk_tree_view_column_new_with_attributes("Res ID", renderer, "text", 0, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree_view), gtk_tree_view_column_new_with_attributes("Stu Name", renderer, "text", 1, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree_view), gtk_tree_view_column_new_with_attributes("Course ID", renderer, "text", 2, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree_view), gtk_tree_view_column_new_with_attributes("Sessional", renderer, "text", 3, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree_view), gtk_tree_view_column_new_with_attributes("Mid", renderer, "text", 4, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree_view), gtk_tree_view_column_new_with_attributes("Final", renderer, "text", 5, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree_view), gtk_tree_view_column_new_with_attributes("Total", renderer, "text", 6, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree_view), gtk_tree_view_column_new_with_attributes("Grade", renderer, "text", 7, NULL));

    GtkWidget *scroll = gtk_scrolled_window_new(NULL, NULL);
    gtk_container_add(GTK_CONTAINER(scroll), tree_view);
    gtk_box_pack_start(GTK_BOX(box), scroll, TRUE, TRUE, 0);
    
    refresh_marks_list();
    return box;
}
