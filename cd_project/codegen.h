// d:\cd_project\codegen.h
#ifndef CODEGEN_H
#define CODEGEN_H

// Function declarations for code generation and semantic checks
// These functions are DEFINED in compiler.c
// and CALLED from parser.y
void generate_begin();
void generate_end();
void check_if_loaded(const char* operation);
void generate_load(const char* filename);
void generate_fillna_mean(const char* col);
void generate_fillna_string(const char* col, const char* val);
void generate_drop(const char* col);
void generate_select(char** columns, int count);
void generate_replace(const char* old_val, const char* new_val, const char* col);
void generate_show_summary();
void generate_print_head(int num_rows);
void generate_dropna(const char* col);
void generate_save(const char* filename);
void generate_rename(const char* old_name, const char* new_name);
void generate_deduplicate(char** columns, int count);
void generate_change_type(const char* col, const char* new_type);
void generate_trim(const char* col);
void generate_case_change(const char* col, int to_upper);
void generate_filter_string(const char* col, const char* op, const char* val);
void generate_filter_numeric(const char* col, const char* op, int val);
void generate_sort(const char* col, int ascending);

#endif // CODEGEN_H
