#include <gtk/gtk.h>
#include <string.h>
#include "gui.h"
#include "data.h"
#include <time.h>

GtkWidget* create_teacher_courses_view() {
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_container_set_border_width(GTK_CONTAINER(box), 20);
    
    GtkWidget *title = gtk_label_new("My Assigned Courses");
    GtkStyleContext *context = gtk_widget_get_style_context(title);
    gtk_style_context_add_class(context, "title-label");
    gtk_widget_set_halign(title, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(box), title, FALSE, FALSE, 0);

    GtkListStore *store = gtk_list_store_new(3, G_TYPE_INT, G_TYPE_STRING, G_TYPE_STRING);
    GtkWidget *tree = gtk_tree_view_new_with_model(GTK_TREE_MODEL(store));
    g_object_unref(store);

   
    int tid = -1;
    int t_count = 0;
    Teacher* ts = load_records(TEACHERS_DAT, sizeof(Teacher), &t_count);
    if(ts) {
        for(int i = 0; i < t_count; i++) {
            if(ts[i].user_id == current_user.id) { tid = ts[i].id; break; }
        }
        free(ts);
    }

    int c_count = 0;
    Course* cs = load_records(COURSES_DAT, sizeof(Course), &c_count);
    GtkTreeIter iter;
    if(cs) {
        for(int i = 0; i < c_count; i++) {
            if(cs[i].teacher_id == tid) {
                gtk_list_store_append(store, &iter);
                gtk_list_store_set(store, &iter, 0, cs[i].id, 1, cs[i].code, 2, cs[i].title, -1);
            }
        }
        free(cs);
    }
    
    GtkCellRenderer *renderer = gtk_cell_renderer_text_new();
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree), gtk_tree_view_column_new_with_attributes("ID", renderer, "text", 0, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree), gtk_tree_view_column_new_with_attributes("Code", renderer, "text", 1, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree), gtk_tree_view_column_new_with_attributes("Title", renderer, "text", 2, NULL));

    GtkWidget *scroll = gtk_scrolled_window_new(NULL, NULL);
    gtk_container_add(GTK_CONTAINER(scroll), tree);
    gtk_box_pack_start(GTK_BOX(box), scroll, TRUE, TRUE, 0);
    return box;
}

static GtkWidget *entry_at_student;
static GtkWidget *entry_at_course;
static GtkWidget *entry_at_date;
static GtkListStore *at_store;

static GtkWidget *entry_eval_course;
static GtkWidget *entry_eval_title;
static GtkWidget *entry_eval_type;
static GtkWidget *eval_tree;
static GtkListStore *eval_store;
static GtkWidget *file_chooser_eval;
static int current_eval_id = -1;

static void refresh_evaluations();
static void refresh_teacher_attendance();
static void refresh_outlines();

static void refresh_teacher_attendance() {
    gtk_list_store_clear(at_store);
    int count = 0;
    Attendance* atts = load_records(ATTENDANCE_DAT, sizeof(Attendance), &count);
    GtkTreeIter iter;
    for(int i=0; i<count; i++) {
        char sname[MAX_NAME] = "Unknown";
        Student *s = find_record_by_id(STUDENTS_DAT, sizeof(Student), atts[i].student_id);
        if(s) { strcpy(sname, s->name); free(s); }

        gtk_list_store_append(at_store, &iter);
        gtk_list_store_set(at_store, &iter, 0, sname, 1, atts[i].course_id, 2, atts[i].date, 3, atts[i].present ? "Present" : "Absent", -1);
    }
    if(atts) free(atts);
}



static GtkListStore *my_at_store;
static void refresh_my_attendance_history() {
    if (!my_at_store) return;
    gtk_list_store_clear(my_at_store);
    int tid = -1;
    int count = 0;
    Teacher* ts = load_records(TEACHERS_DAT, sizeof(Teacher), &count);
    if(ts) {
        for(int i = 0; i < count; i++) {
            if(ts[i].user_id == current_user.id) { tid = ts[i].id; break; }
        }
        free(ts);
    }
    int ta_count = 0;
    TeacherAttendance* tas = load_records(T_ATTENDANCE_DAT, sizeof(TeacherAttendance), &ta_count);
    GtkTreeIter iter;
    if(tas) {
        for(int i = 0; i < ta_count; i++) {
            if(tas[i].teacher_id == tid) {
                gtk_list_store_append(my_at_store, &iter);
                gtk_list_store_set(my_at_store, &iter, 0, tid, 1, tas[i].date, 2, "Present", -1);
            }
        }
        free(tas);
    }
}

static void on_mark_attendance(GtkWidget *widget, gpointer data) {
    (void)widget;
    int is_present = GPOINTER_TO_INT(data);
    int sid = atoi(gtk_entry_get_text(GTK_ENTRY(entry_at_student)));
    int cid = atoi(gtk_entry_get_text(GTK_ENTRY(entry_at_course)));
    const char* date = gtk_entry_get_text(GTK_ENTRY(entry_at_date));
    
    if(sid > 0 && cid > 0 && strlen(date) > 0) {
        Attendance a;
        memset(&a, 0, sizeof(Attendance));
        a.id = get_next_id(ATTENDANCE_DAT, sizeof(Attendance));
        a.student_id = sid;
        a.course_id = cid;
        strcpy(a.date, date);
        a.present = is_present;
        
        save_record(ATTENDANCE_DAT, &a, sizeof(Attendance));
        refresh_teacher_attendance();
        
        gtk_entry_set_text(GTK_ENTRY(entry_at_student), "");
        gtk_entry_set_text(GTK_ENTRY(entry_at_course), "");
        gtk_entry_set_text(GTK_ENTRY(entry_at_date), "");
    }
}

static void on_teacher_checkin(GtkWidget *widget, gpointer data) {
    (void)widget;
    GtkWidget *entry = (GtkWidget*)data;
    const char *date = gtk_entry_get_text(GTK_ENTRY(entry));
    
    if(strlen(date) > 0) {
        int tid = -1;
        int count = 0;
        Teacher* ts = load_records(TEACHERS_DAT, sizeof(Teacher), &count);
        if(ts) {
            for(int i=0; i<count; i++) {
                if(ts[i].user_id == current_user.id) {
                    tid = ts[i].id;
                    break;
                }
            }
            free(ts);
        }
        
        if(tid != -1) {
            TeacherAttendance ta = {0};
            ta.id = get_next_id(T_ATTENDANCE_DAT, sizeof(TeacherAttendance));
            ta.teacher_id = tid;
            strcpy(ta.date, date);
            ta.present = true;
            
            save_record(T_ATTENDANCE_DAT, &ta, sizeof(TeacherAttendance));
            GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(main_window), GTK_DIALOG_DESTROY_WITH_PARENT, GTK_MESSAGE_INFO, GTK_BUTTONS_CLOSE, "Success: Checked in for %s", date);
            gtk_dialog_run(GTK_DIALOG(dialog));
            gtk_widget_destroy(dialog);
            gtk_entry_set_text(GTK_ENTRY(entry), "");
        }
    }
}

GtkWidget* create_teacher_student_attendance_view() {
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_container_set_border_width(GTK_CONTAINER(box), 20);
    
    GtkWidget *title = gtk_label_new("Mark Student Attendance");
    gtk_style_context_add_class(gtk_widget_get_style_context(title), "title-label");
    gtk_widget_set_halign(title, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(box), title, FALSE, FALSE, 0);

    GtkWidget *form_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    entry_at_student = gtk_entry_new(); gtk_entry_set_placeholder_text(GTK_ENTRY(entry_at_student), "Student ID");
    entry_at_course = gtk_entry_new(); gtk_entry_set_placeholder_text(GTK_ENTRY(entry_at_course), "Course ID");
    entry_at_date = gtk_entry_new(); gtk_entry_set_placeholder_text(GTK_ENTRY(entry_at_date), "Date (YYYY-MM-DD)");
    GtkWidget *btn_present = create_button("Mark Present", "success-btn");
    GtkWidget *btn_absent = create_button("Mark Absent", "danger-btn");
    
    g_signal_connect(btn_present, "clicked", G_CALLBACK(on_mark_attendance), GINT_TO_POINTER(1));
    g_signal_connect(btn_absent, "clicked", G_CALLBACK(on_mark_attendance), GINT_TO_POINTER(0));
    
    gtk_box_pack_start(GTK_BOX(form_box), entry_at_student, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(form_box), entry_at_course, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(form_box), entry_at_date, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(form_box), btn_present, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(form_box), btn_absent, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(box), form_box, FALSE, FALSE, 10);

    at_store = gtk_list_store_new(4, G_TYPE_STRING, G_TYPE_INT, G_TYPE_STRING, G_TYPE_STRING);
    GtkWidget *tree = gtk_tree_view_new_with_model(GTK_TREE_MODEL(at_store));
    g_object_unref(at_store);

    GtkCellRenderer *renderer = gtk_cell_renderer_text_new();
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree), gtk_tree_view_column_new_with_attributes("Student Name", renderer, "text", 0, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree), gtk_tree_view_column_new_with_attributes("Course ID", renderer, "text", 1, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree), gtk_tree_view_column_new_with_attributes("Date", renderer, "text", 2, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree), gtk_tree_view_column_new_with_attributes("Status", renderer, "text", 3, NULL));

    GtkWidget *scroll = gtk_scrolled_window_new(NULL, NULL);
    gtk_container_add(GTK_CONTAINER(scroll), tree);
    gtk_box_pack_start(GTK_BOX(box), scroll, TRUE, TRUE, 0);
    refresh_teacher_attendance();
    
    return box;
}

GtkWidget* create_teacher_my_attendance_view() {
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 20);
    gtk_container_set_border_width(GTK_CONTAINER(box), 30);
    
    GtkWidget *self_title = gtk_label_new("My Daily Check-in & History");
    gtk_style_context_add_class(gtk_widget_get_style_context(self_title), "title-label");
    gtk_widget_set_halign(self_title, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(box), self_title, FALSE, FALSE, 0);
    
    GtkWidget *card = gtk_box_new(GTK_ORIENTATION_VERTICAL, 15);
    gtk_style_context_add_class(gtk_widget_get_style_context(card), "card");

    GtkWidget *self_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    GtkWidget *self_date = gtk_entry_new(); gtk_entry_set_placeholder_text(GTK_ENTRY(self_date), "Date (YYYY-MM-DD)");
    GtkWidget *btn_checkin = create_button("Check-in Today", "success-btn");
    g_signal_connect(btn_checkin, "clicked", G_CALLBACK(on_teacher_checkin), self_date);
    
    gtk_box_pack_start(GTK_BOX(self_box), self_date, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(self_box), btn_checkin, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(card), self_box, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(box), card, FALSE, FALSE, 0);

    my_at_store = gtk_list_store_new(3, G_TYPE_INT, G_TYPE_STRING, G_TYPE_STRING);
    GtkWidget *tree = gtk_tree_view_new_with_model(GTK_TREE_MODEL(my_at_store));
    g_object_unref(my_at_store);

    GtkCellRenderer *renderer = gtk_cell_renderer_text_new();
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree), gtk_tree_view_column_new_with_attributes("My ID", renderer, "text", 0, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree), gtk_tree_view_column_new_with_attributes("Date", renderer, "text", 1, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree), gtk_tree_view_column_new_with_attributes("Status", renderer, "text", 2, NULL));

    GtkWidget *scroll = gtk_scrolled_window_new(NULL, NULL);
    gtk_container_add(GTK_CONTAINER(scroll), tree);
    gtk_box_pack_start(GTK_BOX(box), scroll, TRUE, TRUE, 0);

    refresh_my_attendance_history();
    return box;
}



static void refresh_evaluations() {
    if(!eval_store) return;
    gtk_list_store_clear(eval_store);
    int tid = -1;
    int t_count = 0;
    Teacher* ts = load_records(TEACHERS_DAT, sizeof(Teacher), &t_count);
    if(ts) {
        for(int i = 0; i < t_count; i++) {
            if(ts[i].user_id == current_user.id) { tid = ts[i].id; break; }
        }
        free(ts);
    }
    
    int teacher_courses[50]; int tc_count = 0;
    int c_count = 0;
    Course* cs = load_records(COURSES_DAT, sizeof(Course), &c_count);
    if(cs) {
        for(int i = 0; i < c_count; i++) {
            if(cs[i].teacher_id == tid) teacher_courses[tc_count++] = cs[i].id;
        }
        free(cs);
    }

    int count = 0;
    Evaluation* evs = load_records(EVALUATIONS_DAT, sizeof(Evaluation), &count);
    GtkTreeIter iter;
    for(int i=0; i<count; i++) {
        bool match = false;
        for(int j=0; j<tc_count; j++) { if(evs[i].course_id == teacher_courses[j]) { match = true; break; } }
        if(!match) continue;

        gtk_list_store_append(eval_store, &iter);
        const char* fn = strrchr(evs[i].file_path, '\\');
        if(!fn) fn = strrchr(evs[i].file_path, '/');
        const char* display_file = fn ? fn + 1 : (strlen(evs[i].file_path) > 0 ? evs[i].file_path : "No File");
        /* Store both basename (visible) and full path (hidden, col 5) */
        gtk_list_store_set(eval_store, &iter,
            0, evs[i].id, 1, evs[i].course_id, 2, evs[i].title,
            3, evs[i].type, 4, display_file, 5, evs[i].file_path, -1);
    }
    if(evs) free(evs);
}



static void on_edit_evaluation(GtkWidget *widget, gpointer data) {
    (void)widget; (void)data;
    GtkTreeSelection *selection = gtk_tree_view_get_selection(GTK_TREE_VIEW(eval_tree));
    GtkTreeIter iter;
    GtkTreeModel *model;
    if (gtk_tree_selection_get_selected(selection, &model, &iter)) {
        int id, cid;
        char *title, *type;
        gtk_tree_model_get(model, &iter, 0, &id, 1, &cid, 2, &title, 3, &type, -1);
        
        char cid_str[20]; sprintf(cid_str, "%d", cid);
        gtk_entry_set_text(GTK_ENTRY(entry_eval_course), cid_str);
        gtk_entry_set_text(GTK_ENTRY(entry_eval_title), title);
        gtk_entry_set_text(GTK_ENTRY(entry_eval_type), type);
        
        g_free(title); g_free(type);
    }
}

static void on_delete_evaluation(GtkWidget *widget, gpointer data) {
    (void)widget; (void)data;
    GtkTreeSelection *selection = gtk_tree_view_get_selection(GTK_TREE_VIEW(eval_tree));
    GtkTreeIter iter;
    GtkTreeModel *model;
    if (gtk_tree_selection_get_selected(selection, &model, &iter)) {
        int id;
        gtk_tree_model_get(model, &iter, 0, &id, -1);
        delete_record(EVALUATIONS_DAT, id, sizeof(Evaluation));
        refresh_evaluations();
    }
}

static void on_add_evaluation(GtkWidget *widget, gpointer data) {
    (void)widget; (void)data;
    int cid = atoi(gtk_entry_get_text(GTK_ENTRY(entry_eval_course)));
    const char* title = gtk_entry_get_text(GTK_ENTRY(entry_eval_title));
    const char* type = gtk_entry_get_text(GTK_ENTRY(entry_eval_type));
    char *path = gtk_file_chooser_get_filename(GTK_FILE_CHOOSER(file_chooser_eval));
    
    if(cid > 0 && strlen(title)>0) {
        if(!path) {
            GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(main_window), GTK_DIALOG_DESTROY_WITH_PARENT, GTK_MESSAGE_ERROR, GTK_BUTTONS_CLOSE, "Error: Please select a file to upload.");
            gtk_dialog_run(GTK_DIALOG(dialog));
            gtk_widget_destroy(dialog);
            return;
        }

        Evaluation e;
        memset(&e, 0, sizeof(Evaluation));
        e.course_id = cid;
        strcpy(e.title, title);
        strcpy(e.type, type);
        strncpy(e.file_path, path, MAX_PATH - 1);
        g_free(path);
        
        if(current_eval_id != -1) {
            e.id = current_eval_id;
            update_record(EVALUATIONS_DAT, current_eval_id, &e, sizeof(Evaluation));
            current_eval_id = -1;
        } else {
            e.id = get_next_id(EVALUATIONS_DAT, sizeof(Evaluation));
            save_record(EVALUATIONS_DAT, &e, sizeof(Evaluation));
        }
        
        GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(main_window), GTK_DIALOG_DESTROY_WITH_PARENT, GTK_MESSAGE_INFO, GTK_BUTTONS_CLOSE, "Success: Assignment '%s' posted successfully.", title);
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);

        refresh_evaluations();
        gtk_entry_set_text(GTK_ENTRY(entry_eval_course), "");
        gtk_entry_set_text(GTK_ENTRY(entry_eval_title), "");
        gtk_entry_set_text(GTK_ENTRY(entry_eval_type), "");
    } else {
        GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(main_window), GTK_DIALOG_DESTROY_WITH_PARENT, GTK_MESSAGE_ERROR, GTK_BUTTONS_CLOSE, "Error: Course ID and Title are required.");
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
    }
}

GtkWidget* create_teacher_assignments_view() {
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_container_set_border_width(GTK_CONTAINER(box), 20);
    
    GtkWidget *title = gtk_label_new("Create Assignments & Exams");
    GtkStyleContext *context = gtk_widget_get_style_context(title);
    gtk_style_context_add_class(context, "title-label");
    gtk_widget_set_halign(title, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(box), title, FALSE, FALSE, 0);

    GtkWidget *form_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    context = gtk_widget_get_style_context(form_box);
    gtk_style_context_add_class(context, "card");

    GtkWidget *row1 = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    entry_eval_course = gtk_entry_new(); gtk_entry_set_placeholder_text(GTK_ENTRY(entry_eval_course), "Course ID");
    entry_eval_title = gtk_entry_new(); gtk_entry_set_placeholder_text(GTK_ENTRY(entry_eval_title), "Title (e.g. Midterm)");
    entry_eval_type = gtk_entry_new(); gtk_entry_set_placeholder_text(GTK_ENTRY(entry_eval_type), "Type (Exam/Assignment)");
    
    gtk_box_pack_start(GTK_BOX(row1), entry_eval_course, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(row1), entry_eval_title, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(row1), entry_eval_type, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(form_box), row1, FALSE, FALSE, 0);

    GtkWidget *row2 = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 20);
    GtkWidget *lbl_file = gtk_label_new("Select File:");
    file_chooser_eval = gtk_file_chooser_button_new("Choose File", GTK_FILE_CHOOSER_ACTION_OPEN);
    gtk_box_pack_start(GTK_BOX(row2), lbl_file, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(row2), file_chooser_eval, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(form_box), row2, FALSE, FALSE, 10);

    GtkWidget *btn_add_eval = create_button("Upload Task/Evaluation", "success-btn");
    g_signal_connect(btn_add_eval, "clicked", G_CALLBACK(on_add_evaluation), NULL);
    gtk_box_pack_start(GTK_BOX(form_box), btn_add_eval, FALSE, FALSE, 10);

    gtk_box_pack_start(GTK_BOX(box), form_box, FALSE, FALSE, 10);

    eval_store = gtk_list_store_new(6, G_TYPE_INT, G_TYPE_INT, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING);
    eval_tree = gtk_tree_view_new_with_model(GTK_TREE_MODEL(eval_store));
    g_object_unref(eval_store);

    GtkCellRenderer *renderer = gtk_cell_renderer_text_new();
    gtk_tree_view_append_column(GTK_TREE_VIEW(eval_tree), gtk_tree_view_column_new_with_attributes("ID",        renderer, "text", 0, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(eval_tree), gtk_tree_view_column_new_with_attributes("Course ID", renderer, "text", 1, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(eval_tree), gtk_tree_view_column_new_with_attributes("Title",     renderer, "text", 2, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(eval_tree), gtk_tree_view_column_new_with_attributes("Type",      renderer, "text", 3, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(eval_tree), gtk_tree_view_column_new_with_attributes("File",      renderer, "text", 4, NULL));


    GtkWidget *scroll = gtk_scrolled_window_new(NULL, NULL);
    gtk_container_add(GTK_CONTAINER(scroll), eval_tree);
    gtk_box_pack_start(GTK_BOX(box), scroll, TRUE, TRUE, 0);

    GtkWidget *btn_row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    GtkWidget *btn_open_eval = create_button("Open/Download", "success-btn");
    GtkWidget *btn_edit_eval = create_button("Edit Selected", "success-btn");
    GtkWidget *btn_del_eval = create_button("Delete Selected", "danger-btn");
    
    g_signal_connect(btn_open_eval, "clicked", G_CALLBACK(on_open_file), eval_tree);
    g_signal_connect(btn_edit_eval, "clicked", G_CALLBACK(on_edit_evaluation), NULL);
    g_signal_connect(btn_del_eval, "clicked", G_CALLBACK(on_delete_evaluation), NULL);
    
    gtk_box_pack_start(GTK_BOX(btn_row), btn_open_eval, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(btn_row), btn_edit_eval, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(btn_row), btn_del_eval, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(box), btn_row, FALSE, FALSE, 5);

    refresh_evaluations();
    return box;
}

static GtkListStore *outline_store;
static GtkWidget *outline_tree;

static void refresh_outlines() {
    if(!outline_store) return;
    gtk_list_store_clear(outline_store);
    int count = 0;
    CourseOutline* outs = load_records(OUTLINES_DAT, sizeof(CourseOutline), &count);
    GtkTreeIter iter;
    for(int i=0; i<count; i++) {
        gtk_list_store_append(outline_store, &iter);
        const char* fn = strrchr(outs[i].file_path, '\\');
        if(!fn) fn = strrchr(outs[i].file_path, '/');
        const char* display_file = fn ? fn + 1 : (strlen(outs[i].file_path) > 0 ? outs[i].file_path : "No File");
        /* col 2 = display name, col 3 = full path (hidden) */
        gtk_list_store_set(outline_store, &iter,
            0, outs[i].id, 1, outs[i].course_id, 2, display_file, 3, outs[i].file_path, -1);
    }
    if(outs) free(outs);
}

static void on_save_outline(GtkWidget *widget, gpointer data) {
    (void)widget;
    GtkWidget **params = (GtkWidget**)data;
    int cid = atoi(gtk_entry_get_text(GTK_ENTRY(params[0])));
    char *path = gtk_file_chooser_get_filename(GTK_FILE_CHOOSER(params[1]));
    
    if(cid > 0 && path) {
        CourseOutline co;
        memset(&co, 0, sizeof(CourseOutline));
        co.id = get_next_id(OUTLINES_DAT, sizeof(CourseOutline));
        co.course_id = cid;
        strncpy(co.file_path, path, MAX_TITLE - 1);
        g_free(path);
        
        save_record(OUTLINES_DAT, &co, sizeof(CourseOutline));
        refresh_outlines();
        gtk_entry_set_text(GTK_ENTRY(params[0]), "");
    }
}

static void on_delete_outline(GtkWidget *widget, gpointer data) {
    (void)widget; (void)data;
    GtkTreeSelection *selection = gtk_tree_view_get_selection(GTK_TREE_VIEW(outline_tree));
    GtkTreeIter iter;
    GtkTreeModel *model;
    if (gtk_tree_selection_get_selected(selection, &model, &iter)) {
        int id;
        gtk_tree_model_get(model, &iter, 0, &id, -1);
        delete_record(OUTLINES_DAT, id, sizeof(CourseOutline));
        refresh_outlines();
    }
}

GtkWidget* create_teacher_outline_view() {
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 20);
    gtk_container_set_border_width(GTK_CONTAINER(box), 30);
    
    GtkWidget *title = gtk_label_new("Course Outline Management");
    gtk_style_context_add_class(gtk_widget_get_style_context(title), "title-label");
    gtk_widget_set_halign(title, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(box), title, FALSE, FALSE, 0);

    GtkWidget *card = gtk_box_new(GTK_ORIENTATION_VERTICAL, 15);
    gtk_style_context_add_class(gtk_widget_get_style_context(card), "card");
    
    GtkWidget *entry_cid = gtk_entry_new(); gtk_entry_set_placeholder_text(GTK_ENTRY(entry_cid), "Course ID");
    GtkWidget *file_chooser = gtk_file_chooser_button_new("Select Course Outline (Word/PDF)", GTK_FILE_CHOOSER_ACTION_OPEN);
    
    GtkWidget *btn_save = create_button("Upload Outline Document", "success-btn");
    
    static GtkWidget* params[2];
    params[0] = entry_cid;
    params[1] = file_chooser;
    g_signal_connect(btn_save, "clicked", G_CALLBACK(on_save_outline), params);
    
    gtk_box_pack_start(GTK_BOX(card), entry_cid, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(card), file_chooser, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(card), btn_save, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(box), card, FALSE, FALSE, 0);

   
    outline_store = gtk_list_store_new(4, G_TYPE_INT, G_TYPE_INT, G_TYPE_STRING, G_TYPE_STRING);
    outline_tree = gtk_tree_view_new_with_model(GTK_TREE_MODEL(outline_store));
    g_object_unref(outline_store);

    GtkCellRenderer *renderer = gtk_cell_renderer_text_new();
    gtk_tree_view_append_column(GTK_TREE_VIEW(outline_tree), gtk_tree_view_column_new_with_attributes("ID",        renderer, "text", 0, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(outline_tree), gtk_tree_view_column_new_with_attributes("Course ID", renderer, "text", 1, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(outline_tree), gtk_tree_view_column_new_with_attributes("File Name", renderer, "text", 2, NULL));
   

    GtkWidget *scroll = gtk_scrolled_window_new(NULL, NULL);
    gtk_container_add(GTK_CONTAINER(scroll), outline_tree);
    gtk_box_pack_start(GTK_BOX(box), scroll, TRUE, TRUE, 0);

    GtkWidget *btn_row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    GtkWidget *btn_open = create_button("Open/Download Outline", "success-btn");
    GtkWidget *btn_del = create_button("Delete Selected Outline", "danger-btn");
    
    g_signal_connect(btn_open, "clicked", G_CALLBACK(on_open_file), outline_tree);
    g_signal_connect(btn_del, "clicked", G_CALLBACK(on_delete_outline), NULL);
    
    gtk_box_pack_start(GTK_BOX(btn_row), btn_open, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(btn_row), btn_del, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(box), btn_row, FALSE, FALSE, 5);

    refresh_outlines();
    return box;
}


static void on_mark_submission(GtkWidget *widget, gpointer data) {
    (void)widget;
    GtkWidget *tree = (GtkWidget*)data;
    GtkTreeSelection *sel = gtk_tree_view_get_selection(GTK_TREE_VIEW(tree));
    GtkTreeIter iter;
    GtkTreeModel *model;

    if (gtk_tree_selection_get_selected(sel, &model, &iter)) {
        int sub_id;
        gtk_tree_model_get(model, &iter, 0, &sub_id, -1);

        GtkWidget *dialog = gtk_dialog_new_with_buttons("Mark Submission", GTK_WINDOW(main_window),
                                                        GTK_DIALOG_MODAL | GTK_DIALOG_DESTROY_WITH_PARENT,
                                                        "Save", GTK_RESPONSE_ACCEPT,
                                                        "Cancel", GTK_RESPONSE_REJECT, NULL);
        GtkWidget *content = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
        GtkWidget *entry_marks = gtk_entry_new();
        gtk_entry_set_placeholder_text(GTK_ENTRY(entry_marks), "Enter Marks (0-100)");
        gtk_container_add(GTK_CONTAINER(content), entry_marks);
        gtk_widget_show_all(dialog);

        if (gtk_dialog_run(GTK_DIALOG(dialog)) == GTK_RESPONSE_ACCEPT) {
            int marks = atoi(gtk_entry_get_text(GTK_ENTRY(entry_marks)));
            AssignmentSubmission* sub = find_record_by_id(SUBMISSIONS_DAT, sizeof(AssignmentSubmission), sub_id);
            if (sub) {
                sub->marks = marks;
                sub->checked = true;
                update_record(SUBMISSIONS_DAT, sub_id, sub, sizeof(AssignmentSubmission));
                free(sub);
            }
        }
        gtk_widget_destroy(dialog);
    }
}

static GtkListStore *sub_t_store;
static GtkWidget   *sub_t_tree;

static void refresh_teacher_submissions() {
    if (!sub_t_store) return;
    gtk_list_store_clear(sub_t_store);
    int sub_count = 0;
    AssignmentSubmission *subs = load_records(SUBMISSIONS_DAT, sizeof(AssignmentSubmission), &sub_count);
    if (subs) {
        int scount = 0; Student *st_list = load_records(STUDENTS_DAT, sizeof(Student), &scount);
        for (int i = 0; i < sub_count; i++) {
            char sname[MAX_NAME] = "Unknown Student";
            if (st_list) {
                for (int j = 0; j < scount; j++) {
                    if (st_list[j].id == subs[i].student_id) { strcpy(sname, st_list[j].name); break; }
                }
            }
            GtkTreeIter iter;
            gtk_list_store_append(sub_t_store, &iter);
            gtk_list_store_set(sub_t_store, &iter,
                0, subs[i].id, 1, sname, 2, subs[i].file_path,
                3, subs[i].marks, 4, subs[i].checked ? "Marked" : "Pending", -1);
        }
        if (st_list) free(st_list);
        free(subs);
    }
}

GtkWidget* create_teacher_submissions_view() {
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 15);
    gtk_container_set_border_width(GTK_CONTAINER(box), 25);

    GtkWidget *hdr = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    GtkWidget *title = gtk_label_new("Student Assignment Submissions");
    gtk_style_context_add_class(gtk_widget_get_style_context(title), "title-label");
    gtk_widget_set_halign(title, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(hdr), title, TRUE, TRUE, 0);
    GtkWidget *btn_ref = create_button("⟳  Refresh", NULL);
    g_signal_connect(btn_ref, "clicked", G_CALLBACK(refresh_teacher_submissions), NULL);
    gtk_box_pack_end(GTK_BOX(hdr), btn_ref, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(box), hdr, FALSE, FALSE, 0);

    sub_t_store = gtk_list_store_new(5, G_TYPE_INT, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_INT, G_TYPE_STRING);
    sub_t_tree  = gtk_tree_view_new_with_model(GTK_TREE_MODEL(sub_t_store));
    g_object_unref(sub_t_store);

    GtkCellRenderer *renderer = gtk_cell_renderer_text_new();
    gtk_tree_view_append_column(GTK_TREE_VIEW(sub_t_tree), gtk_tree_view_column_new_with_attributes("ID",      renderer, "text", 0, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(sub_t_tree), gtk_tree_view_column_new_with_attributes("Student", renderer, "text", 1, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(sub_t_tree), gtk_tree_view_column_new_with_attributes("File",    renderer, "text", 2, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(sub_t_tree), gtk_tree_view_column_new_with_attributes("Marks",   renderer, "text", 3, NULL));
    gtk_tree_view_append_column(GTK_TREE_VIEW(sub_t_tree), gtk_tree_view_column_new_with_attributes("Status",  renderer, "text", 4, NULL));

    GtkWidget *scroll = gtk_scrolled_window_new(NULL, NULL);
    gtk_container_add(GTK_CONTAINER(scroll), sub_t_tree);
    gtk_box_pack_start(GTK_BOX(box), scroll, TRUE, TRUE, 0);

    GtkWidget *btn_row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    GtkWidget *btn_open = create_button("Open Submission", "success-btn");
    GtkWidget *btn_mark = create_button("Assign Marks",    "success-btn");
    g_signal_connect(btn_open, "clicked", G_CALLBACK(on_open_file),         sub_t_tree);
    g_signal_connect(btn_mark, "clicked", G_CALLBACK(on_mark_submission),   sub_t_tree);
    gtk_box_pack_start(GTK_BOX(btn_row), btn_open, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(btn_row), btn_mark, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(box), btn_row, FALSE, FALSE, 5);

    refresh_teacher_submissions();
    return box;
}
