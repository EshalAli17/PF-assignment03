#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define START_SIZE 10
#define INPUT_LIMIT 1024

void editor_initialize(char ***text_buffer, int *line_count, int *buffer_size) {
    *text_buffer = (char **)malloc(sizeof(char *) * (*buffer_size));
    if (*text_buffer == NULL) {
        exit(EXIT_FAILURE);
    }
    *line_count = 0;
}

void add_content_line(char ***text_buffer, int *line_count, int *buffer_size, int position, const char *input_text) {
    if (position < 0 || position > *line_count) {
        printf("Error: Position out of bounds.\n");
        return;
    }

    if (*line_count >= *buffer_size) {
        *buffer_size *= 2;
        char **temp_ptr = (char **)realloc(*text_buffer, sizeof(char *) * (*buffer_size));
        if (!temp_ptr) {
            exit(EXIT_FAILURE);
        }
        *text_buffer = temp_ptr;
    }

    char *new_line_data = (char *)malloc(strlen(input_text) + 1);
    if (!new_line_data) {
        exit(EXIT_FAILURE);
    }
    strcpy(new_line_data, input_text);

    memmove(&(*text_buffer)[position + 1], &(*text_buffer)[position], sizeof(char *) * (*line_count - position));
    
    (*text_buffer)[position] = new_line_data;
    (*line_count)++;
}

void remove_content_line(char **text_buffer, int *line_count, int position) {
    if (position < 0 || position >= *line_count) {
        printf("Error: Position out of bounds.\n");
        return;
    }
    
    free(text_buffer[position]);
    
    memmove(&text_buffer[position], &text_buffer[position + 1], sizeof(char *) * (*line_count - position - 1));
    (*line_count)--;
}

void display_all_content(char **text_buffer, int line_count) {
    if (line_count == 0) {
        printf("The editor is currently empty.\n");
        return;
    }
    printf("\n--- Current Content ---\n");
    int i;
    for (i = 0; i < line_count; i++) {
        printf("%03d | %s\n", i, text_buffer[i]);
    }
    printf("-----------------------\n");
}

void release_memory(char **text_buffer, int line_count) {
	int i;
    for (i = 0; i < line_count; i++) {
        free(text_buffer[i]);
    }
    free(text_buffer);
}

void optimize_memory(char ***text_buffer, int line_count) {
    char **temp_ptr = (char **)realloc(*text_buffer, sizeof(char *) * line_count);
    if (!temp_ptr && line_count > 0) {
        return;
    }
    if (line_count == 0 && temp_ptr == NULL) {
        *text_buffer = NULL; 
    } else {
        *text_buffer = temp_ptr;
    }
}

void export_to_file(char **text_buffer, int line_count, const char *file_name) {
    FILE *file_handle = fopen(file_name, "w");
    if (!file_handle) {
        perror("Error opening file for writing");
        return;
    }
    int i;
    for (i = 0; i < line_count; i++) {
        fprintf(file_handle, "%s\n", text_buffer[i]);
    }
    fclose(file_handle);
    printf("Content successfully saved to '%s'.\n", file_name);
}

void import_from_file(char ***text_buffer, int *line_count, int *buffer_size, const char *file_name) {
    FILE *file_handle = fopen(file_name, "r");
    if (!file_handle) {
        perror("Error opening file for reading");
        return;
    }

    char temp_line[INPUT_LIMIT];
    while (fgets(temp_line, INPUT_LIMIT, file_handle)) {
        temp_line[strcspn(temp_line, "\n")] = '\0'; 
        add_content_line(text_buffer, line_count, buffer_size, *line_count, temp_line);
    }

    fclose(file_handle);
    printf("Content loaded successfully from '%s'.\n", file_name);
}

int main() {
    char **text_buffer;
    int line_count;
    int buffer_size = START_SIZE;
    
    editor_initialize(&text_buffer, &line_count, &buffer_size);

    int operation_choice;
    char temp_input[INPUT_LIMIT];
    int target_position;

    printf("Welcome to the Dynamic Text Editor (C Edition)!\n");

    while (1) {
        printf("\n== EDITOR MENU ==\n");
        printf("1. Insert New Line\n2. Delete Existing Line\n3. Display All Content\n4. Export to File\n5. Import from File\n6. Optimize Memory (Shrink)\n7. Exit Editor\n>> Enter Choice: ");
        
        if (scanf("%d", &operation_choice) != 1) {
            printf("\nInvalid input. Please enter a number.\n");
            while(getchar() != '\n'); 
            continue;
        }
        getchar(); 

        switch (operation_choice) {
            case 1:
                printf("Enter line number to insert at (0 to %d): ", line_count);
                scanf("%d", &target_position);
                getchar();
                printf("Enter text for the new line: ");
                fgets(temp_input, INPUT_LIMIT, stdin);
                temp_input[strcspn(temp_input, "\n")] = '\0';
                add_content_line(&text_buffer, &line_count, &buffer_size, target_position, temp_input);
                break;

            case 2:
                printf("Enter line number to delete (0 to %d): ", line_count - 1);
                scanf("%d", &target_position);
                getchar();
                remove_content_line(text_buffer, &line_count, target_position);
                break;

            case 3:
                display_all_content(text_buffer, line_count);
                break;

            case 4:
                printf("Enter target file name (to save): ");
                fgets(temp_input, INPUT_LIMIT, stdin);
                temp_input[strcspn(temp_input, "\n")] = '\0';
                export_to_file(text_buffer, line_count, temp_input);
                break;

            case 5:
                printf("Enter source file name (to load): ");
                fgets(temp_input, INPUT_LIMIT, stdin);
                temp_input[strcspn(temp_input, "\n")] = '\0';
                import_from_file(&text_buffer, &line_count, &buffer_size, temp_input);
                break;

            case 6:
                optimize_memory(&text_buffer, line_count);
                buffer_size = line_count;
                printf("Memory usage optimized. New capacity: %d lines.\n", buffer_size);
                break;

            case 7:
                release_memory(text_buffer, line_count);
                printf("\nExiting. Thank you for using the editor!\n");
                exit(0);

            default:
                printf("Invalid choice. Please select a number from the menu.\n");
        }
    }

    return 0;
}
