#ifndef TABLE_FORMATTER_H
#define TABLE_FORMATTER_H

#include <stdint.h>
#include <stdbool.h>

typedef struct {
    char** headers;
    char*** data;
    int num_columns;
    int num_rows;
    int* column_widths;
    bool* right_align;
} table_t;

// Create and manage tables
table_t* table_create(int columns, int rows);
void table_free(table_t* table);

// Set table content
void table_set_header(table_t* table, int col, const char* header);
void table_set_cell(table_t* table, int row, int col, const char* data);
void table_set_right_align(table_t* table, int col, bool align_right);

// Calculate optimal column widths
void table_calculate_widths(table_t* table);

// Print the table
void table_print(table_t* table);

#endif // TABLE_FORMATTER_H
