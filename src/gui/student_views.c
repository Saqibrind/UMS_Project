#include <gtk/gtk.h>
#include <string.h>
#include "gui.h"
#include "data.h"
#include <stdlib.h>

static GtkListStore *course_store;

static void refresh_student_courses() {
    if (!course_store) return;
    gtk_list_store_clear(course_store);

    int dept_id = -1;
    int scount = 0;
    Student *sts = load_records(STUDENTS_DAT, sizeof(Student), &scount);
    if (sts) {
        for (int i = 0; i < scount; i++) {
            if (sts[i].user_id == current_user.id) { dept_id = sts[i].department_id; break; }
        }
        free(sts);
    }
    if (dept_id == -1) return;

    int ccount = 0;
    Course *cs = load_records(COURSES_DAT, sizeof(Course), &ccount);
    if (cs) {
        for (int i = 0; i < ccount; i++) {
            if (cs[i].department_id == dept_id) {
                GtkTreeIter iter;
                gtk_list_store_append(course_store, &iter);
                gtk_list_store_set(course_store, &iter, 0, cs[i].id, 1, cs[i].code, 2, cs[i].title, -1);
            }
        }
        free(cs);
    }
}

GtkWidget* create_student_courses_view() {
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_container_set_border_width(GTK_CONTAINER(box), 20);

    GtkWidget *hdr = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    GtkWidget *title = gtk_label_new("Enrolled Courses & Schedule");
    gtk_style_context_add_class(gtk_widget_get_style_context(title), "title-label");
    gtk_widget_set_halign(title, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(hdr), title, TRUE, TRUE, 0);
    GtkWidget *btn_ref = create_button("⟳  Refresh", NULL);
    g_signal_connect(btn_ref, "clicked", G_CALLBACK(refresh_student_courses), NULL);
    gtk_box_pack_end(GTK_BOX(hdr), btn_ref, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(box), hdr, FALSE, FALSE, 0);

    course_store = gtk_list_store_new(3, G_TYPE_INT, G_TYPE_STRING, G_TYPE_STRING);
    GtkWidget *tree = gtk_tree_view_new_with_model(GTK_TREE_MODEL(course_store));
    g_object_unref(course_store);

    GtkCellRenderer *renderer = gtk_cell_renderer_text_new();
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree), gtk_tree_view_column_new_with_attributes("ID",          renderer, "text", 0, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree), gtk_tree_view_column_new_with_attributes("Course Code", renderer, "text", 1, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree), gtk_tree_view_column_new_with_attributes("Title",       renderer, "text", 2, NULL));

    GtkWidget *scroll = gtk_scrolled_window_new(NULL, NULL);
    gtk_container_add(GTK_CONTAINER(scroll), tree);
    gtk_box_pack_start(GTK_BOX(box), scroll, TRUE, TRUE, 0);

    refresh_student_courses();
    return box;
}


static GtkListStore *att_store;

static void refresh_student_attendance() {
    if (!att_store) return;
    gtk_list_store_clear(att_store);

    int sid = -1;
    int scount = 0;
    Student *sts = load_records(STUDENTS_DAT, sizeof(Student), &scount);
    if (sts) {
        for (int i = 0; i < scount; i++) { if (sts[i].user_id == current_user.id) { sid = sts[i].id; break; } }
        free(sts);
    }
    if (sid == -1) return;

    int acount = 0;
    Attendance *atts = load_records(ATTENDANCE_DAT, sizeof(Attendance), &acount);
    if (atts) {
        for (int i = 0; i < acount; i++) {
            if (atts[i].student_id == sid) {
                GtkTreeIter iter;
                char cid_str[10]; sprintf(cid_str, "%d", atts[i].course_id);
                gtk_list_store_append(att_store, &iter);
                gtk_list_store_set(att_store, &iter,
                    0, atts[i].date,
                    1, cid_str,
                    2, atts[i].present ? "Present" : "Absent", -1);
            }
        }
        free(atts);
    }
}

GtkWidget* create_student_attendance_view() {
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_container_set_border_width(GTK_CONTAINER(box), 20);

    GtkWidget *hdr = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    GtkWidget *title = gtk_label_new("My Attendance Record");
    gtk_style_context_add_class(gtk_widget_get_style_context(title), "title-label");
    gtk_widget_set_halign(title, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(hdr), title, TRUE, TRUE, 0);
    GtkWidget *btn_ref = create_button("⟳  Refresh", NULL);
    g_signal_connect(btn_ref, "clicked", G_CALLBACK(refresh_student_attendance), NULL);
    gtk_box_pack_end(GTK_BOX(hdr), btn_ref, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(box), hdr, FALSE, FALSE, 0);

    att_store = gtk_list_store_new(3, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING);
    GtkWidget *tree = gtk_tree_view_new_with_model(GTK_TREE_MODEL(att_store));
    g_object_unref(att_store);

    GtkCellRenderer *renderer = gtk_cell_renderer_text_new();
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree), gtk_tree_view_column_new_with_attributes("Date",      renderer, "text", 0, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree), gtk_tree_view_column_new_with_attributes("Course ID", renderer, "text", 1, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree), gtk_tree_view_column_new_with_attributes("Status",    renderer, "text", 2, NULL));

    GtkWidget *scroll = gtk_scrolled_window_new(NULL, NULL);
    gtk_container_add(GTK_CONTAINER(scroll), tree);
    gtk_box_pack_start(GTK_BOX(box), scroll, TRUE, TRUE, 0);

    refresh_student_attendance();
    return box;
}


static GtkListStore *asg_store;

static void refresh_student_assignments() {
    if (!asg_store) return;
    gtk_list_store_clear(asg_store);

    int ecount = 0;
    Evaluation *evs = load_records(EVALUATIONS_DAT, sizeof(Evaluation), &ecount);
    if (evs) {
        int c_count = 0;
        Course *courses = load_records(COURSES_DAT, sizeof(Course), &c_count);
        for (int i = 0; i < ecount; i++) {
            char course_name[MAX_TITLE] = "Unknown";
            if (courses) {
                for (int j = 0; j < c_count; j++) {
                    if (courses[j].id == evs[i].course_id) { strcpy(course_name, courses[j].title); break; }
                }
            }
            GtkTreeIter iter;
            gtk_list_store_append(asg_store, &iter);
            gtk_list_store_set(asg_store, &iter,
                0, evs[i].id, 1, course_name, 2, evs[i].title, 3, evs[i].type, -1);
        }
        if (courses) free(courses);
        free(evs);
    }
}

static void on_upload_asg_file(GtkWidget *widget, gpointer data) {
    (void)widget;
    GtkWidget *chooser = (GtkWidget*)data;
    const char *filename = gtk_file_chooser_get_filename(GTK_FILE_CHOOSER(chooser));
    if (!filename) return;

    int sid = -1;
    int scount = 0;
    Student *sts = load_records(STUDENTS_DAT, sizeof(Student), &scount);
    if (sts) {
        for (int i = 0; i < scount; i++) { if (sts[i].user_id == current_user.id) { sid = sts[i].id; break; } }
        free(sts);
    }

    if (sid != -1) {
        AssignmentSubmission sub = {0};
        sub.id = get_next_id(SUBMISSIONS_DAT, sizeof(AssignmentSubmission));
        sub.student_id = sid;
        sub.assignment_id = 1;
        strncpy(sub.file_path, filename, MAX_PATH);
        sub.checked = false;
        sub.marks = 0;
        save_record(SUBMISSIONS_DAT, &sub, sizeof(AssignmentSubmission));

        GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(main_window),
            GTK_DIALOG_DESTROY_WITH_PARENT, GTK_MESSAGE_INFO, GTK_BUTTONS_CLOSE,
            "File '%s' submitted successfully!", g_path_get_basename(filename));
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
    }
}

GtkWidget* create_student_assignments_view() {
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 15);
    gtk_container_set_border_width(GTK_CONTAINER(box), 25);

    GtkWidget *hdr = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    GtkWidget *title = gtk_label_new("Available Assignments");
    gtk_style_context_add_class(gtk_widget_get_style_context(title), "title-label");
    gtk_widget_set_halign(title, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(hdr), title, TRUE, TRUE, 0);
    GtkWidget *btn_ref = create_button("⟳  Refresh", NULL);
    g_signal_connect(btn_ref, "clicked", G_CALLBACK(refresh_student_assignments), NULL);
    gtk_box_pack_end(GTK_BOX(hdr), btn_ref, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(box), hdr, FALSE, FALSE, 0);

    GtkWidget *form_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 15);
    gtk_style_context_add_class(gtk_widget_get_style_context(form_box), "card");
    GtkWidget *lbl_up = gtk_label_new("Submit Work:");
    GtkWidget *file_chooser = gtk_file_chooser_button_new("Select Document", GTK_FILE_CHOOSER_ACTION_OPEN);
    GtkWidget *btn_upload = create_button("Submit Assignment", "success-btn");
    g_signal_connect(btn_upload, "clicked", G_CALLBACK(on_upload_asg_file), file_chooser);
    gtk_box_pack_start(GTK_BOX(form_box), lbl_up, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(form_box), file_chooser, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(form_box), btn_upload, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(box), form_box, FALSE, FALSE, 10);

    asg_store = gtk_list_store_new(4, G_TYPE_INT, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING);
    GtkWidget *tree = gtk_tree_view_new_with_model(GTK_TREE_MODEL(asg_store));
    g_object_unref(asg_store);

    GtkCellRenderer *renderer = gtk_cell_renderer_text_new();
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree), gtk_tree_view_column_new_with_attributes("ID",        renderer, "text", 0, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree), gtk_tree_view_column_new_with_attributes("Course",    renderer, "text", 1, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree), gtk_tree_view_column_new_with_attributes("Title",     renderer, "text", 2, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree), gtk_tree_view_column_new_with_attributes("Type",      renderer, "text", 3, NULL));

    GtkWidget *scroll = gtk_scrolled_window_new(NULL, NULL);
    gtk_container_add(GTK_CONTAINER(scroll), tree);
    gtk_box_pack_start(GTK_BOX(box), scroll, TRUE, TRUE, 0);

    refresh_student_assignments();
    return box;
}


static GtkListStore *results_store;
static GtkWidget   *lbl_gpa_ref;

static void refresh_student_results() {
    if (!results_store) return;
    gtk_list_store_clear(results_store);

    int sid = -1;
    int scount = 0;
    Student *sts = load_records(STUDENTS_DAT, sizeof(Student), &scount);
    if (sts) {
        for (int i = 0; i < scount; i++) { if (sts[i].user_id == current_user.id) { sid = sts[i].id; break; } }
        free(sts);
    }
    if (sid == -1) return;

    int rcount = 0;
    Result *results = load_records(RESULTS_DAT, sizeof(Result), &rcount);
    double total_points = 0;
    int course_count = 0;

    if (results) {
        for (int i = 0; i < rcount; i++) {
            if (results[i].student_id == sid) {
                GtkTreeIter iter;
                char cid_str[32]; sprintf(cid_str, "Course %d", results[i].course_id);
                gtk_list_store_append(results_store, &iter);
                gtk_list_store_set(results_store, &iter,
                    0, cid_str,
                    1, results[i].sessional_marks,
                    2, results[i].mid_marks,
                    3, results[i].final_marks,
                    4, results[i].grade, -1);
                if (strcmp(results[i].grade, "A") == 0)      total_points += 4.0;
                else if (strcmp(results[i].grade, "B") == 0) total_points += 3.0;
                else if (strcmp(results[i].grade, "C") == 0) total_points += 2.0;
                else if (strcmp(results[i].grade, "D") == 0) total_points += 1.0;
                course_count++;
            }
        }
        free(results);
    }

    double gpa = course_count > 0 ? total_points / course_count : 0.0;
    if (lbl_gpa_ref) {
        char gpa_buf[64]; sprintf(gpa_buf, "My Current CGPA: <b>%.2f</b>", gpa);
        gtk_label_set_markup(GTK_LABEL(lbl_gpa_ref), gpa_buf);
    }
}

static void on_export_student_results_csv(GtkWidget *widget, gpointer data) {
    (void)widget; (void)data;
    int active_student_id = -1;
    int count = 0;
    Student *sts = load_records(STUDENTS_DAT, sizeof(Student), &count);
    if (sts) {
        for (int i = 0; i < count; i++) {
            if (sts[i].user_id == current_user.id) { active_student_id = sts[i].id; break; }
        }
        free(sts);
    }
    if (active_student_id == -1) return;

    FILE *f = fopen("My_Results.csv", "w");
    if (!f) return;
    fprintf(f, "Course ID,Sessional,Mid,Final,Total,Grade\n");

    int rcount = 0;
    Result *results = load_records(RESULTS_DAT, sizeof(Result), &rcount);
    if (results) {
        for (int i = 0; i < rcount; i++) {
            if (results[i].student_id == active_student_id) {
                fprintf(f, "%d,%d,%d,%d,%d,%s\n",
                    results[i].course_id, results[i].sessional_marks,
                    results[i].mid_marks, results[i].final_marks,
                    results[i].total_marks, results[i].grade);
            }
        }
        free(results);
    }
    fclose(f);

    GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(main_window),
        GTK_DIALOG_DESTROY_WITH_PARENT, GTK_MESSAGE_INFO, GTK_BUTTONS_CLOSE,
        "Results exported to My_Results.csv successfully!");
    gtk_dialog_run(GTK_DIALOG(dialog));
    gtk_widget_destroy(dialog);
}

GtkWidget* create_student_results_view() {
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_container_set_border_width(GTK_CONTAINER(box), 20);

    GtkWidget *hdr = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    GtkWidget *title = gtk_label_new("Semester Academic Results & GPA");
    gtk_style_context_add_class(gtk_widget_get_style_context(title), "title-label");
    gtk_widget_set_halign(title, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(hdr), title, TRUE, TRUE, 0);
    GtkWidget *btn_ref = create_button("⟳  Refresh", NULL);
    g_signal_connect(btn_ref, "clicked", G_CALLBACK(refresh_student_results), NULL);
    gtk_box_pack_end(GTK_BOX(hdr), btn_ref, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(box), hdr, FALSE, FALSE, 0);

    GtkWidget *info_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 20);
    lbl_gpa_ref = gtk_label_new("Calculating GPA...");
    gtk_style_context_add_class(gtk_widget_get_style_context(lbl_gpa_ref), "card");
    gtk_box_pack_start(GTK_BOX(info_box), lbl_gpa_ref, TRUE, TRUE, 0);
    GtkWidget *btn_export = create_button("Download Report (CSV)", "success-btn");
    g_signal_connect(btn_export, "clicked", G_CALLBACK(on_export_student_results_csv), NULL);
    gtk_box_pack_start(GTK_BOX(info_box), btn_export, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(box), info_box, FALSE, FALSE, 10);

    results_store = gtk_list_store_new(5, G_TYPE_STRING, G_TYPE_INT, G_TYPE_INT, G_TYPE_INT, G_TYPE_STRING);
    GtkWidget *tree = gtk_tree_view_new_with_model(GTK_TREE_MODEL(results_store));
    g_object_unref(results_store);

    GtkCellRenderer *renderer = gtk_cell_renderer_text_new();
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree), gtk_tree_view_column_new_with_attributes("Course Code", renderer, "text", 0, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree), gtk_tree_view_column_new_with_attributes("Sessional",   renderer, "text", 1, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree), gtk_tree_view_column_new_with_attributes("Mid",         renderer, "text", 2, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree), gtk_tree_view_column_new_with_attributes("Final",       renderer, "text", 3, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree), gtk_tree_view_column_new_with_attributes("Grade",       renderer, "text", 4, NULL));

    GtkWidget *scroll = gtk_scrolled_window_new(NULL, NULL);
    gtk_container_add(GTK_CONTAINER(scroll), tree);
    gtk_box_pack_start(GTK_BOX(box), scroll, TRUE, TRUE, 0);

    refresh_student_results();
    return box;
}


static GtkListStore *outline_student_store;
static GtkWidget   *outline_student_tree;

static void refresh_student_outline() {
    if (!outline_student_store) return;
    gtk_list_store_clear(outline_student_store);

    int ocount = 0;
    CourseOutline *outs = load_records(OUTLINES_DAT, sizeof(CourseOutline), &ocount);
    if (!outs) return;

    int ccount = 0; Course *cs = load_records(COURSES_DAT, sizeof(Course), &ccount);
    int tcount = 0; Teacher *ts = load_records(TEACHERS_DAT, sizeof(Teacher), &tcount);

    for (int i = 0; i < ocount; i++) {
        char cname[MAX_TITLE] = "Unknown";
        char tname[MAX_NAME]  = "Unknown";
        if (cs) {
            for (int j = 0; j < ccount; j++) {
                if (cs[j].id == outs[i].course_id) {
                    strcpy(cname, cs[j].title);
                    if (ts) {
                        for (int k = 0; k < tcount; k++) {
                            if (ts[k].id == cs[j].teacher_id) { strcpy(tname, ts[k].name); break; }
                        }
                    }
                    break;
                }
            }
        }
        GtkTreeIter iter;
        gtk_list_store_append(outline_student_store, &iter);
        
        gtk_list_store_set(outline_student_store, &iter,
            0, outs[i].id,
            1, cname,
            2, tname,
            3, outs[i].file_path, -1);
    }
    if (cs) free(cs);
    if (ts) free(ts);
    free(outs);
}

GtkWidget* create_student_outline_view() {
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 15);
    gtk_container_set_border_width(GTK_CONTAINER(box), 25);

    GtkWidget *hdr = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    GtkWidget *title = gtk_label_new("Download Course Outlines");
    gtk_style_context_add_class(gtk_widget_get_style_context(title), "title-label");
    gtk_widget_set_halign(title, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(hdr), title, TRUE, TRUE, 0);
    GtkWidget *btn_ref = create_button("⟳  Refresh", NULL);
    g_signal_connect(btn_ref, "clicked", G_CALLBACK(refresh_student_outline), NULL);
    gtk_box_pack_end(GTK_BOX(hdr), btn_ref, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(box), hdr, FALSE, FALSE, 0);

    
    outline_student_store = gtk_list_store_new(4, G_TYPE_INT, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING);
    outline_student_tree  = gtk_tree_view_new_with_model(GTK_TREE_MODEL(outline_student_store));
    g_object_unref(outline_student_store);

    GtkCellRenderer *renderer = gtk_cell_renderer_text_new();
    gtk_tree_view_append_column(GTK_TREE_VIEW(outline_student_tree), gtk_tree_view_column_new_with_attributes("ID",           renderer, "text", 0, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(outline_student_tree), gtk_tree_view_column_new_with_attributes("Course Title", renderer, "text", 1, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(outline_student_tree), gtk_tree_view_column_new_with_attributes("Teacher",      renderer, "text", 2, NULL));
    

    GtkWidget *scroll = gtk_scrolled_window_new(NULL, NULL);
    gtk_container_add(GTK_CONTAINER(scroll), outline_student_tree);
    gtk_box_pack_start(GTK_BOX(box), scroll, TRUE, TRUE, 0);

    GtkWidget *btn_open = create_button("Open / Download Outline", "success-btn");
    g_signal_connect(btn_open, "clicked", G_CALLBACK(on_open_file), outline_student_tree);
    gtk_box_pack_start(GTK_BOX(box), btn_open, FALSE, FALSE, 5);

    refresh_student_outline();
    return box;
}


static GtkListStore *sub_store;
static GtkWidget   *sub_tree;

static void refresh_student_submissions() {
    if (!sub_store) return;
    gtk_list_store_clear(sub_store);

    int sid = -1;
    int scount = 0;
    Student *sts = load_records(STUDENTS_DAT, sizeof(Student), &scount);
    if (sts) {
        for (int i = 0; i < scount; i++) { if (sts[i].user_id == current_user.id) { sid = sts[i].id; break; } }
        free(sts);
    }
    if (sid == -1) return;

    int sub_count = 0;
    AssignmentSubmission *subs = load_records(SUBMISSIONS_DAT, sizeof(AssignmentSubmission), &sub_count);
    if (subs) {
        for (int i = 0; i < sub_count; i++) {
            if (subs[i].student_id == sid) {
                GtkTreeIter iter;
                gtk_list_store_append(sub_store, &iter);
                gtk_list_store_set(sub_store, &iter,
                    0, subs[i].id,
                    1, subs[i].file_path,
                    2, subs[i].marks,
                    3, subs[i].checked ? "Marked" : "Pending", -1);
            }
        }
        free(subs);
    }
}

static void on_delete_submission(GtkWidget *widget, gpointer data) {
    (void)widget;
    (void)data;
    GtkTreeSelection *sel = gtk_tree_view_get_selection(GTK_TREE_VIEW(sub_tree));
    GtkTreeIter iter;
    GtkTreeModel *model;
    if (gtk_tree_selection_get_selected(sel, &model, &iter)) {
        int id;
        gtk_tree_model_get(model, &iter, 0, &id, -1);
        delete_record(SUBMISSIONS_DAT, id, sizeof(AssignmentSubmission));
        GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(main_window),
            GTK_DIALOG_DESTROY_WITH_PARENT, GTK_MESSAGE_INFO, GTK_BUTTONS_CLOSE,
            "Submission deleted.");
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
        refresh_student_submissions();
    }
}

GtkWidget* create_student_submissions_view() {
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 15);
    gtk_container_set_border_width(GTK_CONTAINER(box), 25);

    GtkWidget *hdr = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    GtkWidget *title = gtk_label_new("My Submitted Assignments");
    gtk_style_context_add_class(gtk_widget_get_style_context(title), "title-label");
    gtk_widget_set_halign(title, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(hdr), title, TRUE, TRUE, 0);
    GtkWidget *btn_ref = create_button("⟳  Refresh", NULL);
    g_signal_connect(btn_ref, "clicked", G_CALLBACK(refresh_student_submissions), NULL);
    gtk_box_pack_end(GTK_BOX(hdr), btn_ref, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(box), hdr, FALSE, FALSE, 0);

   
    sub_store = gtk_list_store_new(4, G_TYPE_INT, G_TYPE_STRING, G_TYPE_INT, G_TYPE_STRING);
    sub_tree  = gtk_tree_view_new_with_model(GTK_TREE_MODEL(sub_store));
    g_object_unref(sub_store);

    GtkCellRenderer *renderer = gtk_cell_renderer_text_new();
    gtk_tree_view_append_column(GTK_TREE_VIEW(sub_tree), gtk_tree_view_column_new_with_attributes("Sub ID",    renderer, "text", 0, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(sub_tree), gtk_tree_view_column_new_with_attributes("File Path", renderer, "text", 1, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(sub_tree), gtk_tree_view_column_new_with_attributes("Marks",     renderer, "text", 2, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(sub_tree), gtk_tree_view_column_new_with_attributes("Status",    renderer, "text", 3, NULL));

    GtkWidget *scroll = gtk_scrolled_window_new(NULL, NULL);
    gtk_container_add(GTK_CONTAINER(scroll), sub_tree);
    gtk_box_pack_start(GTK_BOX(box), scroll, TRUE, TRUE, 0);

    GtkWidget *btn_row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    GtkWidget *btn_open = create_button("Open File",          "success-btn");
    GtkWidget *btn_del  = create_button("Delete Submission",  "danger-btn");
    g_signal_connect(btn_open, "clicked", G_CALLBACK(on_open_file),         sub_tree);
    g_signal_connect(btn_del,  "clicked", G_CALLBACK(on_delete_submission), NULL);
    gtk_box_pack_start(GTK_BOX(btn_row), btn_open, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(btn_row), btn_del,  TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(box), btn_row, FALSE, FALSE, 5);

    refresh_student_submissions();
    return box;
}
