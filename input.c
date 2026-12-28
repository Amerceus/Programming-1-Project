#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>
#include "input.h"
#include "definitions.h"

#define INPUT_LEN 50   

void console_startup(void) {
    system("");}

void clear_screen(void) {
    printf("\033[2J\033[H");}

void pause_screen(void) {
    char line[INPUT_LEN + 1];
    printf("\nPress Enter to continue...");
    read_line(line, INPUT_LEN);}

void end_screen(void) {
    char line[INPUT_LEN + 1];
    printf("\nPress Enter to close the game...");
    read_line(line, INPUT_LEN);}

void print_error(const char *msg) {
    printf(COLOR_RED "%s" COLOR_RESET "\n", msg);}

void print_success(const char *msg) {
    printf(COLOR_GREEN "%s" COLOR_RESET "\n", msg);}

int read_line(char str[], int n) {
    int ch, i = 0, tooLong = 0;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        if (i < n) {
            str[i] = (char)ch;
            i++;
        } else {
            tooLong = 1;} }
    str[i] = '\0';
    if (ch == EOF && i == 0) {  
        printf("\nInput closed. Goodbye!\n");
        exit(0);
    }
    if (tooLong)
        return n + 1;
    return i;}

int string_to_Int(const char str[]) {
    int i = 0, digits = 0, value = 0;

    while (str[i] == ' ')                 
        i++;
    while (isdigit((unsigned char)str[i])) {
        digits++;
        if (digits > 9)                  
            return -1;
        value = value * 10 + (str[i] - '0');
        i++;
    }
    while (str[i] == ' ')                
        i++;
    if (digits == 0 || str[i] != '\0')    
        return -1;
    return value;}

int read_int(const char *prompt, int min, int max) {
    char line[INPUT_LEN + 1];
    int length, value;
    while (1) {
        printf("%s", prompt);
        length = read_line(line, INPUT_LEN);
        value = string_to_Int(line);
        if (length <= INPUT_LEN && value >= min && value <= max)
            return value;
        printf(COLOR_RED "Invalid input. Enter a whole number from %d to %d."
               COLOR_RESET "\n", min, max);}}

char read_command(const char *prompt, const char *allowed) {
    char line[INPUT_LEN + 1];
    char c;
    int length, i;
    while (1) {
        printf("%s", prompt);
        length = read_line(line, INPUT_LEN);
        if (length == 1) {
            c = (char)toupper((unsigned char)line[0]);
            for (i = 0; allowed[i] != '\0'; i++) {
                if (allowed[i] == c)
                    return c;}}
        print_error("Invalid command. Please try again.");
    }}

int is_valid_name(const char name[]) {
    int i;
    if (!isalpha((unsigned char)name[0]))   
        return 0;
    for (i = 0; name[i] != '\0'; i++) {
        if (!isalpha((unsigned char)name[i]) && name[i] != '-')
            return 0;}
    return 1;}

void read_name(const char *prompt, char name[]) {
    int length, i;
    while (1) {
        printf("%s", prompt);
        length = read_line(name, MAX_NAME_PART);
        if (length <= MAX_NAME_PART && is_valid_name(name))
            break;
        printf(COLOR_RED "Invalid name. Use 1 to %d English letters, no spaces."
               COLOR_RESET "\n", MAX_NAME_PART);
    }
    name[0] = (char)toupper((unsigned char)name[0]);
    for (i = 1; name[i] != '\0'; i++)
        name[i] = (char)tolower((unsigned char)name[i]);}

void read_middle_name(const char *prompt, char name[]) {
    int length, i;
    while (1) {
        printf("%s", prompt);
        length = read_line(name, MAX_NAME_PART);
        int isInitialWithDot = (length == 2 && isalpha((unsigned char)name[0]) && name[1] == '.');
        int isFullName = (length <= MAX_NAME_PART && is_valid_name(name));
        if (isInitialWithDot || isFullName)
            break;
        printf(COLOR_RED "Invalid middle name. Use 1 to %d English letters, or an initial (e.g. M.)."
               COLOR_RESET "\n", MAX_NAME_PART);
    }
    name[0] = (char)toupper((unsigned char)name[0]);
    for (i = 1; name[i] != '\0'; i++)
        name[i] = (char)tolower((unsigned char)name[i]);}
        
void get_timestamp(char str[]) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(str, MAX_TIMESTAMP + 1, "%Y-%m-%d %H:%M:%S", t);}

void get_date(char str[]) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(str, MAX_DATE + 1, "%d/%m/%Y", t);}

void toLowerStr(const char *inputString, char *outputString)
{
    int i;
    for (i=0; inputString[i] != '\0'; i++)
        {
            outputString[i] = (char)tolower((unsigned char)inputString[i]);
        }
    outputString[i]='\0';
}
