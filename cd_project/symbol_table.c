/* symbol_table.c: Implementation of a simple symbol table for column names */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "symbol_table.h"

#define MAX_LINE_LEN 1024

// Add a column to the symbol table (linked list)
Node* add_column(Node* head, const char* name) {
    Node* new_node = (Node*)malloc(sizeof(Node));
    if (!new_node) {
        perror("Failed to allocate memory for new column node");
        exit(EXIT_FAILURE);
    }
    new_node->name = strdup(name);
    new_node->next = head;
    return new_node;
}

// Find a column in the symbol table. Returns 1 if found, 0 otherwise.
int find_column(Node* head, const char* name) {
    Node* current = head;
    while (current != NULL) {
        if (strcmp(current->name, name) == 0) {
            return 1; // Found
        }
        current = current->next;
    }
    return 0; // Not found
}

// Remove a column from the symbol table. Returns the new head.
Node* remove_column(Node* head, const char* name) {
    Node *current = head, *prev = NULL;

    // If head node itself holds the key to be deleted
    if (current != NULL && strcmp(current->name, name) == 0) {
        head = current->next; // Changed head
        free(current->name);
        free(current); // free old head
        return head;
    }

    // Search for the key to be deleted
    while (current != NULL && strcmp(current->name, name) != 0) {
        prev = current;
        current = current->next;
    }

    // If key was not present in linked list
    if (current == NULL) return head;

    // Unlink the node from linked list
    prev->next = current->next;
    free(current->name);
    free(current);
    return head;
}

// Rename a column in the symbol table.
Node* rename_column(Node* head, const char* old_name, const char* new_name) {
    Node* current = head;
    while (current != NULL) {
        if (strcmp(current->name, old_name) == 0) {
            free(current->name);
            current->name = strdup(new_name);
            return head;
        }
        current = current->next;
    }
    return head;
}

// Free all memory used by the symbol table
void free_table(Node* head) {
    Node* current = head;
    while (current != NULL) {
        Node* next = current->next;
        free(current->name);
        free(current);
        current = next;
    }
}

// Rebuilds the symbol table to only contain the columns from a SELECT statement
Node* update_for_select(Node* head, char** columns, int count) {
    free_table(head); // Free the old table
    Node* new_head = NULL;
    // Add columns in reverse order to maintain original order in the list
    for (int i = count - 1; i >= 0; i--) {
        new_head = add_column(new_head, columns[i]);
    }
    return new_head;
}

// Reads the first line of a CSV file to populate the symbol table
Node* populate_from_csv(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        // This error will be caught by pandas later, but good to handle
        fprintf(stderr, "Semantic Warning: Could not open '%s' to read header. Column validation will be skipped for now.\n", filename);
        return NULL;
    }

    char line[MAX_LINE_LEN];
    if (fgets(line, sizeof(line), file) == NULL) {
        fclose(file);
        return NULL; // Empty file
    }
    fclose(file);

    // Remove newline character if present
    line[strcspn(line, "\r\n")] = 0;

    // Create a mutable copy for strtok, as it modifies the string
    char* line_copy = strdup(line);
    if (!line_copy) {
        perror("Failed to duplicate line for parsing");
        return NULL;
    }

    Node* head = NULL;
    char* token = strtok(line_copy, ",");
    
    // We build the list in reverse, then we will reverse it to keep order.
    while (token != NULL) {
        head = add_column(head, token);
        token = strtok(NULL, ",");
    }

    // Reverse the list to maintain original column order
    Node *prev = NULL, *current = head, *next = NULL;
    while (current != NULL) {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }

    free(line_copy); // Free the mutable copy
    return prev; // New head
}