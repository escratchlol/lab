#include <stdio.h>
#include <locale.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

int Toupper(const char* str, char* up);
int exclamation_mark(char* str, int size);
int change_two_char(char* str);
int CountTwoLetterWords(const char* str);

static int utf8_char_len(unsigned char c);
static unsigned int utf8_decode(const char* s, int* len);
static int utf8_encode(unsigned int cp, char* out);
static unsigned int utf8_toupper(unsigned int cp);

int main() {
    setlocale(LC_ALL, "Russian");

    puts("задание 1");
    char name[50];
    char greeting[100];
    puts("Пожалуйста, введите ваше имя: ");
    scanf("%49s", name);
    strcpy(greeting, "Привет, ");
    strcat(greeting, name);
    puts(greeting);

    puts("задание 1.2");
    char up[50];
    Toupper(name, up);
    strcpy(greeting, "Привет, ");
    strcat(greeting, up);
    puts(greeting);

    puts("задание 1 3");
    strcpy(greeting, "Привет, ");
    strcat(greeting, name);
    exclamation_mark(greeting, 40);
    puts(greeting);

    puts("задание 2");
    puts("в имени две первые буквы менялись местами:");
    change_two_char(name);
    strcpy(greeting, "Привет, ");
    strcat(greeting, name);
    puts(greeting);

    puts("задание 3");
    char line[100];
    puts("Введите строку: ");
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
    fgets(line, sizeof(line), stdin);
    int count = CountTwoLetterWords(line);
    printf("Количество слов из двух букв: %d\n", count);
    return 0;
}

static int utf8_char_len(unsigned char c) {
    if (c < 0x80) return 1;
    if ((c >> 5) == 0x6) return 2;
    if ((c >> 4) == 0xE) return 3;
    if ((c >> 3) == 0x1E) return 4;
    return 1;
}

static unsigned int utf8_decode(const char* s, int* len) {
    unsigned char c = (unsigned char)s[0];
    if (c < 0x80) { *len = 1; return c; }
    if ((c >> 5) == 0x6) {
        *len = 2;
        return ((unsigned int)(c & 0x1F) << 6) |
               ((unsigned int)(s[1] & 0x3F));
    }
    if ((c >> 4) == 0xE) {
        *len = 3;
        return ((unsigned int)(c & 0x0F) << 12) |
               ((unsigned int)(s[1] & 0x3F) << 6) |
               ((unsigned int)(s[2] & 0x3F));
    }
    *len = 1;
    return c;
}

static int utf8_encode(unsigned int cp, char* out) {
    if (cp < 0x80) {
        out[0] = (char)cp;
        return 1;
    }
    if (cp < 0x800) {
        out[0] = (char)(0xC0 | (cp >> 6));
        out[1] = (char)(0x80 | (cp & 0x3F));
        return 2;
    }
    if (cp < 0x10000) {
        out[0] = (char)(0xE0 | (cp >> 12));
        out[1] = (char)(0x80 | ((cp >> 6) & 0x3F));
        out[2] = (char)(0x80 | (cp & 0x3F));
        return 3;
    }
    out[0] = (char)(0xF0 | (cp >> 18));
    out[1] = (char)(0x80 | ((cp >> 12) & 0x3F));
    out[2] = (char)(0x80 | ((cp >> 6) & 0x3F));
    out[3] = (char)(0x80 | (cp & 0x3F));
    return 4;
}

static unsigned int utf8_toupper(unsigned int cp) {
    if (cp >= 'a' && cp <= 'z') return cp - 'a' + 'A';
    if (cp >= 0x0430 && cp <= 0x044F) return cp - 0x20;      /* а–я -> А–Я */
    if (cp == 0x0451) return 0x0401;                         /* ё -> Ё */
    return cp;
}

int Toupper(const char* str, char* up) {
    int i = 0, j = 0;
    while (str[i] != '\0') {
        int len = 0;
        unsigned int cp = utf8_decode(str + i, &len);
        cp = utf8_toupper(cp);
        j += utf8_encode(cp, up + j);
        i += len;
    }
    up[j] = '\0';
    return 0;
}

int exclamation_mark(char* str, int size) {
    int len = (int)strlen(str);
    while (len < size) {
        str[len++] = '!';
    }
    str[len] = '\0';
    return 0;
}

int change_two_char(char* str) {
    int len1 = 0, len2 = 0;
    if (str[0] == '\0') return 0;
    utf8_decode(str, &len1);
    if (str[len1] == '\0') return 0;
    utf8_decode(str + len1, &len2);

    char first[5], second[5];
    memcpy(first, str, len1);
    memcpy(second, str + len1, len2);

    char tmp[256];
    int pos = 0;
    memcpy(tmp + pos, second, len2); pos += len2;
    memcpy(tmp + pos, first, len1);  pos += len1;
    strcpy(tmp + pos, str + len1 + len2);

    strcpy(str, tmp);
    return 0;
}

int CountTwoLetterWords(const char* str) {
    int count = 0;
    int i = 0;
    while (str[i] != '\0') {
        while (str[i] != '\0' && isspace((unsigned char)str[i]))
            i++;
        if (str[i] == '\0') break;

        int start = i;
        int chars = 0;
        while (str[i] != '\0' && !isspace((unsigned char)str[i])) {
            int len = 0;
            utf8_decode(str + i, &len);
            i += len;
            chars++;
        }

        if (chars == 2)
            count++;
        (void)start;
    }
    return count;
}
