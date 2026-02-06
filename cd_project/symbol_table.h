#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

// Node for the linked list symbol table
typedef struct Node {
    char* name;
    struct Node* next;
} Node;

// Function declarations for managing the symbol table
Node* add_column(Node* head, const char* name);
Node* remove_column(Node* head, const char* name);
Node* rename_column(Node* head, const char* old_name, const char* new_name);
int find_column(Node* head, const char* name);
void free_table(Node* head);
void print_table(Node* head); // For debugging
Node* populate_from_csv(const char* filename);
Node* update_for_select(Node* head, char** columns, int count);

#endif // SYMBOL_TABLE_H