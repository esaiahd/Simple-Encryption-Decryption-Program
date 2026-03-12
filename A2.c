#include <stdio.h>
#include <string.h>

void make_new_name(char *new_name, char *original_name) {
    strcpy(new_name, "new-");
    strcat(new_name, original_name);
    new_name[19] = '\0'; 
    printf("New filename = %s\n", new_name); 
}

int is_alpha(char c) {
    if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')) {
        return 1;
    } else {
        return 0;
    }   
}   

int is_digit(char c) {
    if (c >= '0' && c <= '9') {
        return 1;
    } else {
        return 0;
    }   
}

int is_valid_password(char *password) {
    int len = strlen(password);
    printf("Password length = %d\n", len);

    if (len < 8) { 
        printf("The password needs to have at least 8 characters.\n");
    }
    
    int has_alpha = 0, has_digit = 0;
    for (int i = 0; i < len; i++) {
        if (is_alpha(password[i])) has_alpha = 1;
        else if (is_digit(password[i])) has_digit = 1;
    }

    // Valid and return
    if (has_alpha && has_digit) {
        return 1;
    }
    
    // Not valid, print reasons
    if (!has_alpha) {
        printf("The password needs to contain at least 1 alphabetical character.\n");
    }
    if (!has_digit) {
        printf("The password needs to contain at least 1 digit.\n");
    }   
    return 0;
}


void perform_XOR(char *input_filename, char *output_filename, char *password) {
    FILE *input_file = fopen(input_filename, "rb");
    FILE *new_file = fopen(output_filename, "wb");

    int password_len = strlen(password);
    unsigned char buffer[16]; // blocks up to 15 bytes

    int bytes_read;
    while ((bytes_read = fread(buffer, 1, password_len, input_file)) > 0) {
        for (int i = 0; i < bytes_read; i++) {
            buffer[i] = buffer[i] ^ password[i];
        }
        fwrite(buffer, 1, bytes_read, new_file);
    }
    fclose(input_file);
    fclose(new_file);
}

void print_first_five(char *filename) {
    FILE *file = fopen(filename, "rb");
    
    unsigned char byte;
    for (int i = 0; i < 5; i++) {
        if (fread(&byte, 1, 1, file) != 1)
            break;
        printf("%02x\n", byte);
    }
    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: ./A2 filename password\n");
        return 1;  
    }

    char *original_filename = argv[1];
    char *password = argv[2];
    char new_filename[20]; 
    
    make_new_name(new_filename, original_filename);

    if (!is_valid_password(password)) {
        return 1;
    }

    perform_XOR(original_filename, new_filename, password);
    print_first_five(new_filename);

    return 0;                  
}

// cd Downloads/"210 Assignment 5"/Resources

// ./A2 auckland.jpg abcd1234
// ./A2 auckland.jpg xyz0123456
// ./A2 auckland.jpg 1234567
// ./A2 encrypted.jpg abcd1234
// ./A2 sample1 abcde1234

