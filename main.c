#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

static FILE* init(void);
char* readline(FILE *f);
bool remove_line(FILE **f, long line_to_remove);
bool append_line(FILE **f, const char *str);
void show_lines(FILE *f);


int main(int argc, char *argv[])
{
    FILE *f = init();
    if (!f) return 1;

    char *str = NULL;
    size_t str_len = 0;
    
    if (argc >= 3) {
        if (!strcmp(argv[1], "add")) {
            for (int i = 2; i < argc; ++i) 
            {
                str_len += strlen(argv[i]);
                if (i + 1 < argc)
                    str_len += 1; 
            }
            str = malloc(str_len + 1);
            if (!str) {
                fclose(f);
                return 1;
            }
            str[0] = '\0';
            for (int i = 2; i < argc; ++i) 
            {
                strcat(str, argv[i]);
                if (i + 1 < argc)
                    strcat(str, " ");
            }
            
            if (!append_line(&f, str)) { 
                free(str);
                fclose(f);
                return 1;
            }
            free(str);
            str = NULL;
        } else if (!strcmp(argv[1], "del")) {
           if (!remove_line(&f, atol(argv[2]))) { 
               if (f) {
                   fclose(f);
               }
               return 1;
           }
        }
    }
    else if(argc == 1)
    {
        show_lines(f); 
    }
    
    if (f) {
        fclose(f); 
    }
    
    return 0; 
}

static FILE* init(void)
{
    FILE *f = fopen("todo.dat", "w");
    if (f) {
        fclose(f);                 
        f = fopen("todo.dat", "r"); 
        if (!f) {
            perror("Erreur ouverture en lecture");
            return NULL;
        }
        return f;
    } else {
    perror("Erreur ouverture en écriture");
    return NULL;
}
}

char* readline(FILE *f)
{
    if (!f)
        return NULL; 

    size_t size = 128; 
    size_t len = 0;
    char* buffer = malloc(size);
    int c;

    if (!buffer)
        return NULL;

    while ((c = fgetc(f)) != EOF)
    {
        if (len + 1 >= size)
        {
            size *= 2;
            char* tmp = realloc(buffer, size); 
            if (!tmp)
            {
                free(buffer);
                return NULL;
            }
            buffer = tmp;
        }

        if (c == '\r')  
            continue;

        buffer[len++] = (char)c; 

        if (c == '\n') 
            break;
    }

    if (len == 0 && c == EOF) 
    {
        free(buffer);
        return NULL;
    }

    buffer[len] = '\0';
    return buffer;
}

bool remove_line(FILE **f, long line_to_remove)
{
    if (!f || !*f || line_to_remove < 1)
        return false;

    FILE *tmp = fopen(".__tmp__", "w"); 
    if (!tmp)
        return false;

    rewind(*f);

    long current_line = 1;
    int c;

    while ((c = fgetc(*f)) != EOF)
    {
        if (current_line != line_to_remove)
            fputc(c, tmp);

        if (c == '\n')
            current_line++;
    }

    fclose(tmp);
    fclose(*f); 

    remove("todo.dat");
    rename(".__tmp__", "todo.dat");

    *f = fopen("todo.dat", "r");
    if (!*f)
        return false;

    return true;
}

bool append_line(FILE **f, const char *str){
    *f = freopen("todo.dat", "a", *f);
    if (!*f) {
        perror("todo.dat");
        return false;
    }
    fprintf(*f, "%s\n", str);
    fflush(*f);
    return true;
}

void show_lines(FILE *f){
    if (f) {
            rewind(f);
            char *line;
            long line_num = 1;
            while ((line = readline(f)) != NULL) {
                printf( " %ld  :  %s", line_num, line);
                free(line);
                line_num++;
            }
    }
}