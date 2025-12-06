#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_FIELD 100
#define MAX_COURSE_FIELD 20
#define TYPE_FIELD 10
#define DATE_FIELD 11
#define FOCUS_FIELD 10
#define STARTING_COUNT 10
typedef struct {
    int uniqueID;
    char full_name[MAX_NAME_FIELD],course_enrollment[MAX_COURSE_FIELD],club_status[TYPE_FIELD],enroll_date[DATE_FIELD];
	char birth_date[DATE_FIELD], primary_focus[FOCUS_FIELD];
} MemberRecord;

MemberRecord *member_list = NULL;
int record_count = 0;
int max_capacity = STARTING_COUNT;


void data_load_handler(const char *file_source);
void data_save_handler(const char *file_target);
void register_new_member(MemberRecord new_record, const char *file_target);
void modify_existing_record(int member_id, const char *file_target);
void remove_member_record(int member_id, const char *file_target);
void view_all_records();
void create_filtered_report(const char *course, const char *club_type);
int locate_record_index(int member_id);

int main() {
    member_list = (MemberRecord *)malloc(sizeof(MemberRecord) * max_capacity);
    if (!member_list) {
        perror("FATAL ERROR: Failed to allocate initial memory for records");
        exit(EXIT_FAILURE);
    }
    data_load_handler("club_data.bin");

    int user_action;
    while (1) {
        char name_buffer[MAX_NAME_FIELD];
        int id_input;
        char course_buf[MAX_COURSE_FIELD], club_buf[TYPE_FIELD], focus_buf[FOCUS_FIELD], enroll_buf[DATE_FIELD], birth_buf[DATE_FIELD];

        printf("\n\n=== University Club Membership System ===\n");
        printf("1. Register New Member\n");
        printf("2. Modify Member Details\n");
        printf("3. Remove Member Entry\n");
        printf("4. Display All Members\n");
        printf("5. Generate Course & Club Report\n");
        printf("6. Save & Exit\n");
        printf(">> Select Option: ");

        if (scanf("%d", &user_action) != 1) {
            printf("Invalid input. Please enter a number.\n");
            while(getchar() != '\n'); 
            continue;
        }
        getchar(); 
        switch (user_action) {
            case 1: // Register
                printf("\n-- New Registration --\n");
                printf("Enter Unique Member ID: ");
                scanf("%d", &id_input);
                getchar();
                if (locate_record_index(id_input) != -1) {
                    printf("Error: Member ID %d already exists!\n", id_input);
                    break;
                }
                
                printf("Enter Full Name: ");
                fgets(name_buffer, MAX_NAME_FIELD, stdin);
                name_buffer[strcspn(name_buffer, "\n")] = '\0';

                printf("Enter Course (e.g., CS, SE, AI): ");
                fgets(course_buf, MAX_COURSE_FIELD, stdin);
                course_buf[strcspn(course_buf, "\n")] = '\0';

                printf("Enter Club Status (IEEE/ACM): ");
                fgets(club_buf, TYPE_FIELD, stdin);
                club_buf[strcspn(club_buf, "\n")] = '\0';

                printf("Enter Enrollment Date (YYYY-MM-DD): ");
                fgets(enroll_buf, DATE_FIELD, stdin);
                enroll_buf[strcspn(enroll_buf, "\n")] = '\0';

                printf("Enter Date of Birth (YYYY-MM-DD): ");
                fgets(birth_buf, DATE_FIELD, stdin);
                birth_buf[strcspn(birth_buf, "\n")] = '\0';

                printf("Enter Area of Focus (e.g., IEEE/ACM/Both): ");
                fgets(focus_buf, FOCUS_FIELD, stdin);
                focus_buf[strcspn(focus_buf, "\n")] = '\0';

                MemberRecord new_entry;
                new_entry.uniqueID = id_input;
                strcpy(new_entry.full_name, name_buffer);
                strcpy(new_entry.course_enrollment, course_buf);
                strcpy(new_entry.club_status, club_buf);
                strcpy(new_entry.enroll_date, enroll_buf);
                strcpy(new_entry.birth_date, birth_buf);
                strcpy(new_entry.primary_focus, focus_buf);

                register_new_member(new_entry, "club_data.bin");
                break;

            case 2: // Update
                printf("Enter Member ID to modify details for: ");
                scanf("%d", &id_input);
                getchar();
                modify_existing_record(id_input, "club_data.bin");
                break;

            case 3: // Delete
                printf("Enter Member ID to remove: ");
                scanf("%d", &id_input);
                getchar();
                remove_member_record(id_input, "club_data.bin");
                break;

            case 4: // View All
                view_all_records();
                break;

            case 5: // Report
                printf("Enter Course to filter by (e.g., CS): ");
                fgets(course_buf, MAX_COURSE_FIELD, stdin);
                course_buf[strcspn(course_buf, "\n")] = '\0';
                
                printf("Enter Club Type to filter by (IEEE/ACM/Both): ");
                fgets(club_buf, TYPE_FIELD, stdin);
                club_buf[strcspn(club_buf, "\n")] = '\0';
                
                create_filtered_report(course_buf, club_buf);
                break;

            case 6: // Exit
                data_save_handler("club_data.bin");
                free(member_list);
                printf("\nData saved. Shutting down system. Goodbye!\n");
                exit(0);

            default:
                printf("Option not recognized. Try again.\n");
        }
    }
    return 0;
}


void data_load_handler(const char *file_source) {
    FILE *file_ptr = fopen(file_source, "rb");
    if (!file_ptr) {
        printf("INFO: Data file not found. Initializing empty system.\n");
        return;
    }

    fseek(file_ptr, 0, SEEK_END);
    long data_size = ftell(file_ptr);
    rewind(file_ptr);
    int items_on_file = data_size / sizeof(MemberRecord);

    if (items_on_file > max_capacity) {
        max_capacity = items_on_file;
        MemberRecord *temp_realloc = (MemberRecord *)realloc(member_list, sizeof(MemberRecord) * max_capacity);
        if (!temp_realloc) {
            perror("FATAL ERROR: Memory reallocation failed during load");
            fclose(file_ptr);
            exit(EXIT_FAILURE);
        }
        member_list = temp_realloc;
    }

    fread(member_list, sizeof(MemberRecord), items_on_file, file_ptr);
    record_count = items_on_file;
    fclose(file_ptr);
    printf("INFO: %d records loaded successfully.\n", record_count);
}

void data_save_handler(const char *file_target) {
    FILE *file_ptr = fopen(file_target, "wb");
    if (!file_ptr) {
        perror("Error: Failed to open file for saving");
        return;
    }
    fwrite(member_list, sizeof(MemberRecord), record_count, file_ptr);
    fclose(file_ptr);
}

void register_new_member(MemberRecord new_record, const char *file_target) {
    if (record_count >= max_capacity) {
        max_capacity *= 2;
        MemberRecord *temp_realloc = (MemberRecord *)realloc(member_list, sizeof(MemberRecord) * max_capacity);
        if (!temp_realloc) {
            perror("FATAL ERROR: Failed to resize array");
            exit(EXIT_FAILURE);
        }
        member_list = temp_realloc;
    }
    member_list[record_count++] = new_record;
    data_save_handler(file_target);
    printf("New member registered successfully.\n");
}

int locate_record_index(int member_id) {
	int i;
    for (i = 0; i < record_count; i++) {
        if (member_list[i].uniqueID == member_id)
            return i;
    }
    return -1;
}

void modify_existing_record(int member_id, const char *file_target) {
    int target_index = locate_record_index(member_id);
    if (target_index == -1) {
        printf("Error: Member ID not found.\n");
        return;
    }

    char course_buf[MAX_COURSE_FIELD], club_buf[TYPE_FIELD];
    
    printf("Enter new Course Enrollment (current: %s): ", member_list[target_index].course_enrollment);
    fgets(course_buf, MAX_COURSE_FIELD, stdin);
    course_buf[strcspn(course_buf, "\n")] = '\0';
    if (strlen(course_buf) > 0) strcpy(member_list[target_index].course_enrollment, course_buf);

    printf("Enter new Club Status (current: %s): ", member_list[target_index].club_status);
    fgets(club_buf, TYPE_FIELD, stdin);
    club_buf[strcspn(club_buf, "\n")] = '\0';
    if (strlen(club_buf) > 0) strcpy(member_list[target_index].club_status, club_buf);

    data_save_handler(file_target);
    printf("Record updated successfully for Member ID %d.\n", member_id);
}

void remove_member_record(int member_id, const char *file_target) {
    int target_index = locate_record_index(member_id);
    if (target_index == -1) {
        printf("Error: Member ID not found.\n");
        return;
    }
    
    // Shift elements left to fill the gap
    int i;
    for (i = target_index; i < record_count - 1; i++) {
        member_list[i] = member_list[i + 1];
    }
    record_count--;
    data_save_handler(file_target);
    printf("Member ID %d removed successfully.\n", member_id);
}

void view_all_records() {
    if (record_count == 0) {
        printf("\nDatabase is currently empty.\n");
        return;
    }
    printf("\n\n--- Full Member Roster (%d total) ---\n", record_count);
    int i;
    for (i = 0; i < record_count; i++) {
        printf("ID: %d, Name: %s, Course: %s, Club: %s, Reg Date: %s, DOB: %s, Focus: %s\n",
               member_list[i].uniqueID,
               member_list[i].full_name,
               member_list[i].course_enrollment,
               member_list[i].club_status,
               member_list[i].enroll_date,
               member_list[i].birth_date,
               member_list[i].primary_focus); }
}

void create_filtered_report(const char *course, const char *club_type) {
    printf("\n\n--- Filtered Report: Course '%s', Club Type '%s' ---\n", course, club_type);
    int found_count = 0;
    int i;
    for (i = 0; i < record_count; i++) {
        if (strcmp(member_list[i].course_enrollment, course) == 0) {
            int club_match = (strcmp(member_list[i].club_status, club_type) == 0) ||
                             (strcmp(member_list[i].primary_focus, club_type) == 0) ||
                             (strcmp(club_type, "Both") == 0); // Special case for "Both" filter
            
            if (club_match) {
                printf("ID: %d, Name: %s, Status: %s\n",
                       member_list[i].uniqueID, member_list[i].full_name, member_list[i].club_status);
                found_count++;
            } } }
    if (found_count == 0) {
        printf("No records found matching the criteria.\n");
    }
}
