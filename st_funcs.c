// strlen strcpy strcat strcmp strchr strdup (f)puts (f)gets getline strstr
// puts strchr strlen strcpy strncpy strcat strncat fgets strdup getline
#include <stdio.h>
#include <math.h>
#include <stdbool.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>

int FindStringLength(const char* string);
int CompareTwoStrings(const char* first_string, const char* second_string);
int Strcat(char* destination,const char* source);
int Strcpy(char* destination, const char* source);
char* Strchr(const char* stroka, int symbol);
int Puts(const char* stroka);
int Strncpy(char* destination, const char* source, int count);
int Strncat(char* destination, const char* source, int count);
char* Fgets(char *str, int num, FILE *stream);
int Getline(char* stroka);
char* Strstr(const char* str, const char* substr);
char* Strdup( const char *str1 );
int Atoi(const char* str);
int CharToInt(const char ch);
char* Itoa(int number, char* stroka);
int FindIntLength(int number);
char InttoChar(int number);
void DoubleToStr(double number, char* stroka, int tochnost);
double Strtod(const char* stroka);


// int atoi(const char*) (string->int) void itoa(int, char*)(int->string) void double_to_str(double, char*)(опционально) double strtod(const char*) (string->double)

int main() {
    FILE *myfile;
    myfile = fopen("hello.txt", "r");
    fclose(myfile);
    char strokaa[1000] = "";
    DoubleToStr(1234.567899, strokaa, 4);
    printf("%s", strokaa);
    /* double i = Strtod("21.96434576897675");
    printf("%lg", i); */
    // printf("%s", strokaa);
    // printf("length %d\n", FindStringLength("1234"));
    // char* link = Strdup("Hello");
    // printf("%s", link);
    /* char* b = Strstr(strokaa, "ababc");
    // printf("%s", b);
    int num = Atoi("   9876781");
    // int number = FindIntLength(1);
    char* a = Itoa(123454, strokaa);
    printf("%s", strokaa);*/
    

    /*const char str[] = "abcdefg";
    char* b = Strstr(str, "bc");`
    printf("%c", *b);*/

    // 0x01020304 -> 0x01, 0x02, 0x03, 0x04 : BIG-ENDIAN
    // 0x01020304 -> 0x04, 0x03, 0x02, 0x01 : LITTLE-ENDIAN
    // 0x00000010 -> 0x10, 0x00, 0x00, 0x00 
    // strict aliasing -fno-strict-aliasing
}


void DoubleToStr(double number, char* stroka, const int tochnost) {
    double tsel = 0;
    double drob = modf(number, &tsel);
    // printf("drob: %lg\n", drob);
    int dlina_stroki = FindIntLength(tsel);
    Itoa(tsel, stroka);
    // printf("tsel in stroka: %s\n", stroka);
    int new_tsel = floor(drob * pow(10, tochnost));
    
    // printf("new_tsel: %d\n", new_tsel);
    // printf("new_tsel in str_drob_tsel: %s\n", str_drob_tsel);
    Strcat(stroka, ".");
    stroka += dlina_stroki;
    Strcat(stroka, "abcdefg");

    // printf("Result stroka: %s\n", stroka);
}

double Strtod(const char* stroka) {
    double summ = 0;
    int index = 0;
    int count = 0;
    int full_length = FindStringLength(stroka);
    for (; stroka[count] != '.'; count++);
    count--;
    for (; stroka[index] != '.'; index++) {
        printf("%c\n", stroka[index]);
        summ += CharToInt(stroka[index]) * pow(10, count--);
    }
    double summ2 = 0; 
    int number = full_length - index;
    index++;
    number--;
    int x = number;
    for (; stroka[index] != '\0'; index++) {
        summ2 += CharToInt(stroka[index]) * pow(10, --number);
        printf("%d\n", number);
    }
    /*int drob_count = 0;
    for (; stroka[index + drob_count] != '\0'; drob_count++) {
        printf("%c", stroka[index + drob_count]);
    } */
    summ = summ + (summ2 / pow(10, x)); 
    return (summ);
}


char* Itoa(int number, char* stroka) {
    int index = 0;
    int intlength = FindIntLength(number);
    for (; (number / 10) > 0; number /= 10) {
        stroka[intlength - 1] = InttoChar(number % 10);
        intlength--;
    }
    stroka[intlength - 1] = InttoChar(number % 10);
    return stroka;
}

int FindIntLength(int number) {
    if (number == 0) {
        return 1;
    }
    int index = 0;
    for (; ((number) > 0); number = number / 10) {
        index++;
    }
    return index;
}


int Atoi(const char* str) {
    for (; *str == ' '; str++); // пропускаем пробелы
    int summ = 0;
    int index = 0;
    int desyat = 1;
    int length = FindStringLength(str);
    str += (length - 1);
    for (; index <= (length - 1); index++) {
        summ += CharToInt(*str) * desyat;
        desyat *= 10;
        str--;
    } 
    return summ;
}


int CharToInt(const char ch) {
    return ch - '0';
}

char InttoChar(int number) {
    return number + '0';
}

char* Strdup(const char *str ) {
    int index = 0;
    int length = FindStringLength(str);
    char* link = (char*) malloc(length * sizeof(char));
    for (; str[index] != '\0'; index++) {
        link[index] = str[index];
    }
    return link;
}

int Getline(char* stroka) {
    int index = 0;
    char ch = getchar();
    for (; ch != '\n'; index++) {
        stroka[index] = ch;
        ch = getchar();
    }
    return index;
}

char* Fgets(char *str, int num, FILE* stream) {
    char ch = fgetc(stream);
    for (int i = 0; ch != '\0' && ch != EOF && i < num; i++) {
        str[i] = ch;
        ch = fgetc(stream); }
    return str;
}

int Strncpy(char* destination, const char* source, int count) {
    int i = 0;
    for (; source[i] != '\0' && i < count; i++) {
        destination[i] = source[i];
    }
}

char* Strchr(const char* stroka, int symbol) {
    int i = 0; 
    for (; stroka[i] != symbol; i++) {
        if (stroka[i] == '\0') {
            return NULL;
        }
    }
    return (char*) stroka + i;
}

int Puts(const char* stroka) {
    for (int i = 0; stroka[i] != '\0'; i++) {
        putchar(stroka[i]);
    }
    putchar('\n');
}

/* char* Strstr(const char* str, const char* substr) {
    int index = 0;
    int str_index = 0;
    int substr_index = 0;
    while (true) {
        if (str[str_index] == substr[substr_index]) {
            substr_index++;
            if (*substr == '\0') {
                return (char *) str + str_index;
            }
        } else {
            substr_index = 0;
        }
        str_index++;
    }
} */


char* Strstr(const char* str, const char* substr) {
    bool flag;
    int str_index = 0;
    int substr_index = 0;
    // алгоритм рабина-карпа
    for (; str[str_index] != '\0'; str_index++) {
        if (str[str_index] == substr[0]) {
            flag = true;
            substr_index = 0;
            for (; substr[substr_index] != '\0'; substr_index++) {
                if (str[str_index + substr_index] != substr[substr_index]) {
                    flag = false;
                }
            }
            if (flag) {
                return (char*) str + str_index;
            }
        }
        
    }
}

int Strcat(char* destination, const char* source) {
    int index = 0;
    for (; destination[index] != '\0'; index++);
    for (int j = index; source[j - index] != '\0'; j++) {
        destination[j] = source[j - index];
    }
}

int Strncat(char* destination, const char* source, int count) {
    int index = 0;
    for (; destination[index] != '\0'; index++);
    for (int j = index; source[j - index] != '\0' && (j < (count + index)); j++) {
        destination[j] = source[j - index];
    }
}



int Strcpy(char* destination, const char* source) {
    int i = 0;
    for (; source[i] != '\0'; i++) {
        destination[i] = source[i];
    }
    destination[i] = '\0';
}


int FindStringLength(const char* string) {
    int index = 0;
    while (string[index] != '\0') {
        index++;
    }
    return index;
}

int CompareTwoStrings(const char* first_string, const char* second_string) {
// TODO make return value like of standard strcmp
    int index = 0;
    while (first_string[index] != '\0' || second_string[index] != '\0') {
        if (first_string[index] != second_string[index]) {
            return false;
        }
        index++;
    }
    if (first_string[index] != second_string[index]) {
        return false;
    }
    return true;
}