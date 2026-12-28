#ifndef INPUT_H
#define INPUT_H
                 

void console_startup(void);
void clear_screen(void);
void pause_screen(void);
void end_screen(void);
void print_error(const char *msg);
void print_success(const char *msg);
int  read_line(char str[], int n);
int  read_int(const char *prompt, int min, int max);
char read_command(const char *prompt, const char *allowed);
void read_name(const char *prompt, char name[]);
void read_middle_name(const char *prompt, char name[]);
void get_timestamp(char str[]);
void get_date(char str[]);
void toLowerStr(const char *inputString, char *outputString);

#endif
