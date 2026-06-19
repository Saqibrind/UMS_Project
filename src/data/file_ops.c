#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include "data.h"

struct BaseRecord {
    int id;
};

#ifdef _WIN32
#include <direct.h>
#define MKDIR(path) _mkdir(path)
#else
#define MKDIR(path) mkdir(path, 0777)
#endif

void init_db() {
    MKDIR("dbs");
}

int get_next_id(const char* filepath, int record_size) {
    FILE* f = fopen(filepath, "rb");
    if (!f) return 1;
    
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    if (size == 0) {
        fclose(f);
        return 1;
    }
    
    fseek(f, size - record_size, SEEK_SET);
    void *buffer = malloc(record_size);
    if(buffer) {
        fread(buffer, record_size, 1, f);
    }
    fclose(f);
    
    if(!buffer) return 1;
    
    struct BaseRecord* last_record = (struct BaseRecord*)buffer;
    int next = last_record->id + 1;
    free(buffer);
    
    return next;
}

int save_record(const char* filepath, void* record, int record_size) {
    FILE* f = fopen(filepath, "ab");
    if (!f) {
        perror("Failed to open file for saving");
        return 0;
    }
    
    struct BaseRecord* rec = (struct BaseRecord*)record;
    if (rec->id == 0) {
        rec->id = get_next_id(filepath, record_size);
    }
    
    size_t written = fwrite(record, record_size, 1, f);
    fclose(f);
    return written == 1;
}

void* load_records(const char* filepath, int record_size, int* count) {
    *count = 0;
    FILE* f = fopen(filepath, "rb");
    if (!f) {
        return NULL;
    }
    
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    rewind(f);
    
    if (size == 0) {
        fclose(f);
        return NULL;
    }
    
    *count = size / record_size;
    void* data = malloc(size);
    if(data) {
        fread(data, record_size, *count, f);
    }
    fclose(f);
    
    return data;
}

int update_record(const char* filepath, int id, void* new_record, int record_size) {
    FILE* f = fopen(filepath, "rb+");
    if (!f) return 0;
    
    int found = 0;
    long pos = 0;
    void *buffer = malloc(record_size);
    
    while (fread(buffer, record_size, 1, f) == 1) {
        struct BaseRecord* curr = (struct BaseRecord*)buffer;
        if (curr->id == id) {
            fseek(f, pos, SEEK_SET);
            fwrite(new_record, record_size, 1, f);
            found = 1;
            break;
        }
        pos += record_size;
    }
    
    free(buffer);
    fclose(f);
    return found;
}

int delete_record(const char* filepath, int id, int record_size) {
    FILE* f = fopen(filepath, "rb");
    if (!f) return 0;
    
    FILE* temp = fopen("dbs/temp.dat", "wb");
    if (!temp) {
        fclose(f);
        return 0;
    }
    
    int deleted = 0;
    void *buffer = malloc(record_size);
    
    while (fread(buffer, record_size, 1, f) == 1) {
        struct BaseRecord* curr = (struct BaseRecord*)buffer;
        if (curr->id != id) {
            fwrite(buffer, record_size, 1, temp);
        } else {
            deleted = 1;
        }
    }
    
    free(buffer);
    fclose(f);
    fclose(temp);
    
    if (deleted) {
        remove(filepath);
        rename("dbs/temp.dat", filepath);
    } else {
        remove("dbs/temp.dat");
    }
    
    return deleted;
}

void* find_record_by_id(const char* filepath, int record_size, int id) {
    FILE* f = fopen(filepath, "rb");
    if (!f) {
        return NULL;
    }
    
    void *buffer = malloc(record_size);
    while (fread(buffer, record_size, 1, f) == 1) {
        struct BaseRecord* curr = (struct BaseRecord*)buffer;
        if (curr->id == id) {
            fclose(f);
            return buffer;
        }
    }
    
    free(buffer);
    fclose(f);
    return NULL;
}
