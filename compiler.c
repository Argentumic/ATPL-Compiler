#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#include <stdbool.h>
//#include <wchar.h>
#define MAX_PATH_LENGTH 255  //Максимальна довжина шляху до файлу який потрібно зкомпілювати
#define FILE_EXTENSION "atpl" //Файлове розширення для файлів, які можна компілювати, зазвичай "atpl" (artem tarabas programming language)
#define FILE_EXTENSION_LENGTH 5 //довжина файлового розширення, зазвичай 5
#define MAX_LINE_LENGTH 255 //Максимальна довжина рядку в мові ATPL
#define AMOUNT_OF_KEYWORDS 2 //Кількість ключових слів в мові ATPL
#define MAX_KEYWORD_LENGTH 20 //Максимальна довжина ключових слів

int check_semicolons(FILE *src_file_ptr){
    wchar_t buff[MAX_LINE_LENGTH];
    while (fgetws(buff,MAX_LINE_LENGTH,src_file_ptr) != NULL){ //перевірка файлу, який потрібно зкомпілювати на правильність ;
        int line_length = 0;
        bool is_semicolon_placement_valid = 0;
        for (int i = 0; buff[i] != L'\0'; i++){
            if (buff[i] == L'\n'){
                continue;
            }
            line_length++;
        }
        wchar_t last_char = buff[line_length-1];
        if (last_char == L'{' || last_char == L'}' || last_char == L';'){
            is_semicolon_placement_valid = 1;
        }
        if (!is_semicolon_placement_valid){
            printf("ERROR: ; is missing in line %ls",buff);
            return -1;
        }
    }
    fclose(src_file_ptr);
    return 0;
}



int main(int argc, char *argv[]){
    setlocale(LC_ALL, "");


    wchar_t keywd_array[AMOUNT_OF_KEYWORDS][MAX_KEYWORD_LENGTH]; //Список всіх ключових слів в ATPL
    wcscpy(keywd_array[0],L"хвалитиАртема");
    wcscpy(keywd_array[1],L"надрукувати");


    if (argc>2){ //Перевірка на те, чи було передано правильну кількість аргуметів, очікуєтсья що аргумент буде один
        printf("ERROR: Too many arguments, expected 1, got %d", argc-1);
        return -1;
    }else if (argc<2){
        printf("ERROR: Too little arguments, expected 1, got %d", argc-1);
        return -1;
    }
    
    char src_path[MAX_PATH_LENGTH] = {0}; //шлях до файлу, який потрібно зкомпілювати
    strcpy(src_path, argv[1]);

    //бажано було б зробити перевірку додаткову, бо якщо ввести файл aatpl то компілятор буде пробувати його зкомпілювати

    int dot_index = 0; //індекс останньої крапки в шляху до файлу, який потрібно зкомпілювати
    for (int i = 0; src_path[i] != '\0'; i++){
        if (src_path[i] == '.'){
            dot_index = i;
        }
    }

    char file_extension[FILE_EXTENSION_LENGTH] = {0}; //файлове розширення файлу, який потрібно зкомпілювати
    for (int i = dot_index+1; src_path[i] != '\0'; i++){
        file_extension[i-dot_index-1] = src_path[i];
    }

    if (strcmp(file_extension,FILE_EXTENSION) != 0){ //перевірка правильності файлового розширення, чутливе до регістру
        printf("ERROR: Wrong file extension, expected .%s, got .%s", FILE_EXTENSION, file_extension);
        return -1;
    }
    
    FILE *src_file_ptr = fopen(src_path, "r"); //вказівник на файл, який потрібно зкомпілювати
    if (src_file_ptr == NULL){ //перевірка успішності читання файлу, який потрібно зкомпілювати
        printf("ERROR: File is not found or could not be opened");
        return -1;
    }

    char prod_path[MAX_PATH_LENGTH] = {0}; //шлях до файлу, в якому буде зкомпільований код на мові С
    strcpy(prod_path, argv[1]);
    prod_path[dot_index+1]='c';
    prod_path[dot_index+2]='\0';

    FILE *prod_file_ptr = fopen(prod_path, "w"); //вказівник на файл, в якому буде зкомпільований код на мові С
    if (prod_file_ptr == NULL){ //перевірка успішності читання файлу, в якому буде зкомпільований код на мові С
        printf("ERROR: File could not be created");
        return -1;
    }

    if(check_semicolons(src_file_ptr) == -1){ //перевірка правильності розстановки ;, якщо неправильно повернеться -1 і власне -1 повертаємо
        return -1;
    }
    src_file_ptr = fopen(src_path, "r"); //в функції перевірки файл закривається, бо там він читається до кінця, відкриваємо його наново

    fprintf(prod_file_ptr,"#include <stdio.h>\n");
    fprintf(prod_file_ptr,"int main(){\n");

    wchar_t buff[MAX_LINE_LENGTH];
    while (fgetws(buff,MAX_LINE_LENGTH,src_file_ptr) != NULL){ //перевірка файлу, який потрібно зкомпілювати на наявність ключових слів
        int line_length = 0;
        wchar_t *line_buff = NULL;
        for (int i = 0; buff[i] != L'\0'; i++){
            if (buff[i] == L'\n' || buff[i] == L';'){
                continue;
            }
            if (buff[i] == L'('){
                break;
            }
            line_length++;
        }
        line_buff = realloc(line_buff,sizeof(wchar_t)*(line_length+1));
        for (int i = 0; i < line_length; i++){
            line_buff[i] = buff[i];
            line_buff[i+1] = L'\0';
            bool has_keywd = 0;
            int keywd_index = 0;
            for (int j = 0; j < AMOUNT_OF_KEYWORDS; j++){
                if (wcscmp(line_buff, keywd_array[j]) == 0){
                    has_keywd = 1;
                    keywd_index = j;
                    break;
                }
            }
            if (has_keywd){
                switch (keywd_index){
                case 0:  //хвалитиАртема
                    fprintf(prod_file_ptr,"printf(\"Good job Artem!\\n\");\n");
                    break;
                case 1: //надрукувати
                    fprintf(prod_file_ptr,"printf");
                    for (int j = line_length; buff[j] != L'\0'; j++){
                        fputwc(buff[j], prod_file_ptr);
                        if (buff[j] == L')' && buff[j-1] != L'\\'){
                            fputwc(L';', prod_file_ptr);
                            fputwc(L'\n', prod_file_ptr);
                            break;
                        }                                 
                    }                    
                    break;
                }
            }
        }
    }

    fprintf(prod_file_ptr,"}");

    fclose(src_file_ptr);
    fclose(prod_file_ptr);
    return 0;
}
