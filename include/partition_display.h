#ifndef PARTITION_DISPLAY_H
#define PARTITION_DISPLAY_H

#include "pico/stdlib.h"
#include "sd_analyzer.h"

// Enhanced partition information structure
typedef struct {
    uint8_t type;
    uint32_t start_lba;
    uint32_t size_sectors;
    char name[64];
    char filesystem[32];
    char volume_label[64];  // Actual filesystem volume label
    bool bootable;
    bool active;
    uint8_t status;
    char type_description[32];
    char status_description[16];
} enhanced_partition_info_t;

// Table formatting options
typedef struct {
    bool show_status;
    bool show_type_hex;
    bool show_volume_labels;
    bool use_long_names;
    int name_width;
    int size_width;
} table_format_options_t;

// Function declarations
void partition_display_print_table_header(const table_format_options_t* options);
void partition_display_print_partition_row(int partition_num, 
                                          const enhanced_partition_info_t* partition,
                                          const table_format_options_t* options);
void partition_display_print_table_footer(void);
void partition_display_print_unified_table(const enhanced_partition_info_t* partitions,
                                          int partition_count,
                                          const char* table_type);

// Partition information enhancement
int partition_display_enhance_partition_info(enhanced_partition_info_t* enhanced,
                                            const partition_info_t* basic);
void partition_display_get_type_description(uint8_t type, char* description, size_t size);
void partition_display_get_status_description(uint8_t status, bool bootable, 
                                             char* description, size_t size);
int partition_display_get_volume_label(uint32_t start_lba, const char* filesystem,
                                     char* label, size_t label_size);

// Utility functions
void partition_display_format_size(uint64_t size_bytes, char* output, size_t output_size);
void partition_display_format_size_detailed(uint64_t size_bytes, char* output, size_t output_size);
const char* partition_display_get_display_name(const enhanced_partition_info_t* partition);

#endif // PARTITION_DISPLAY_H
