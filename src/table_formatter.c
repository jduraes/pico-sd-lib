#include "table_formatter.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

table_t* table_create(int columns, int rows) {
    table_t* table = malloc(sizeof(table_t));
    if (!table) return NULL;
    
    table->num_columns = columns;
    table->num_rows = rows;
    
    // Allocate headers
    table->headers = calloc(columns, sizeof(char*));
    table->column_widths = calloc(columns, sizeof(int));
    table->right_align = calloc(columns, sizeof(bool));
    
    // Allocate data
    table->data = malloc(rows * sizeof(char**));
    for (int i = 0; i < rows; i++) {
        table->data[i] = calloc(columns, sizeof(char*));
    }
    
    return table;
}

void table_free(table_t* table) {
    if (!table) return;
    
    // Free headers
    for (int i = 0; i < table->num_columns; i++) {
        free(table->headers[i]);
    }
    free(table->headers);
    
    // Free data
    for (int row = 0; row < table->num_rows; row++) {
        for (int col = 0; col < table->num_columns; col++) {
            free(table->data[row][col]);
        }
        free(table->data[row]);
    }
    free(table->data);
    
    free(table->column_widths);
    free(table->right_align);
    free(table);
}

void table_set_header(table_t* table, int col, const char* header) {
    if (col < 0 || col >= table->num_columns) return;
    
    free(table->headers[col]);
    table->headers[col] = strdup(header);
}

void table_set_cell(table_t* table, int row, int col, const char* data) {
    if (row < 0 || row >= table->num_rows || col < 0 || col >= table->num_columns) return;
    
    free(table->data[row][col]);
    table->data[row][col] = strdup(data);
}

void table_set_right_align(table_t* table, int col, bool align_right) {
    if (col < 0 || col >= table->num_columns) return;
    table->right_align[col] = align_right;
}

void table_calculate_widths(table_t* table) {
    // Initialize with header lengths
    for (int col = 0; col < table->num_columns; col++) {
        table->column_widths[col] = table->headers[col] ? strlen(table->headers[col]) : 0;
    }
    
    // Check data lengths
    for (int row = 0; row < table->num_rows; row++) {
        for (int col = 0; col < table->num_columns; col++) {
            if (table->data[row][col]) {
                int len = strlen(table->data[row][col]);
                if (len > table->column_widths[col]) {
                    table->column_widths[col] = len;
                }
            }
        }
    }
    
    // Add padding (1 space on each side)
    for (int col = 0; col < table->num_columns; col++) {
        table->column_widths[col] += 2;
    }
}

static void print_separator(table_t* table) {
    printf("+");
    for (int col = 0; col < table->num_columns; col++) {
        for (int i = 0; i < table->column_widths[col]; i++) {
            printf("-");
        }
        printf("+");
    }
    printf("\n");
}

void table_print(table_t* table) {
    if (!table) return;
    
    table_calculate_widths(table);
    
    // Top border
    print_separator(table);
    
    // Headers
    printf("|");
    for (int col = 0; col < table->num_columns; col++) {
        const char* header = table->headers[col] ? table->headers[col] : "";
        int padding = table->column_widths[col] - strlen(header);
        int left_pad = padding / 2;
        int right_pad = padding - left_pad;
        
        printf("%*s%s%*s|", left_pad, "", header, right_pad, "");
    }
    printf("\n");
    
    // Header separator
    print_separator(table);
    
    // Data rows
    for (int row = 0; row < table->num_rows; row++) {
        printf("|");
        for (int col = 0; col < table->num_columns; col++) {
            const char* data = table->data[row][col] ? table->data[row][col] : "";
            int padding = table->column_widths[col] - strlen(data);
            
            if (table->right_align[col]) {
                printf("%*s%s |", padding - 1, "", data);
            } else {
                printf(" %s%*s|", data, padding - 1, "");
            }
        }
        printf("\n");
    }
    
    // Bottom border
    print_separator(table);
}
