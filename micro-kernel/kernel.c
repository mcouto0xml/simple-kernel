#define VIDEO_MEMORY 0xB8000
#define WHITE_ON_BLACK 0x0F

char* video_memory = (char*) VIDEO_MEMORY;
int cursor = 0; // anda de 2 em dois na memória (caractere e posição) 0 é a primeira linha 160 é a segunda

// ====================================================================== //
//                         FUNÇÕES DE VIDEO                               //
// ====================================================================== //

// Escreve um caractere na tela na posição atual do cursor
void putchar(char c) {
    if (c == '\n') {
        cursor = (cursor / 160 + 1) * 160; // pular linha (80 colunas * 2 bytes)
        return;
    }
    video_memory[cursor++] = c;
    video_memory[cursor++] = WHITE_ON_BLACK;
}

// Escreve uma string inteira até achar "\0"
void print_string(const char* str) {
    while (*str) {
        putchar(*str++);
    }
}

// ====================================================================== //
//                         FUNÇÕES AUXILIARES                             //
// ====================================================================== //

// Confere o tamanho da string
int strlen(const char* str) {
    int len = 0;
    while (str[len]) len++;
    return len;
}

// Comparação de string, continua um loop até que seja diferente
int strcmp(const char* a, const char* b) {
    while (*a && (*a == *b)) {
        a++; b++;
    }
    return *(unsigned char*)a - *(unsigned char*)b;
}

// Copia uma string para outra
void strcpy(char* dest, const char* src) {
    while ((*dest++ = *src++));
}

// Confere se a string é um ´digito
int isdigit(char c) {
    return (c >= '0' && c <= '9');
}

// Transforma a string em lower
char tolower(char c) {
    if (c >= 'A' && c <= 'Z') return c + 32;
    return c;
}

// ====================================================================== //
//                         PRINT COM VARIÁVEL                             //
// ====================================================================== //

// 
void printk(const char* fmt, ...) {
    char* arg = (char*)(&fmt + 1);
    char buffer[32];

    while (*fmt) {
        if (*fmt == '%') {
            fmt++;
            switch (*fmt) {
                case 'c':
                    putchar(*((char*)arg));
                    arg += sizeof(char);
                    break;
                case 's':
                    print_string(*((char**)arg));
                    arg += sizeof(char*);
                    break;
                default:
                    putchar('%');
                    putchar(*fmt);
                    break;
            }
        } else {
            putchar(*fmt);
        }
        fmt++;
    }
}

// ====================================================================== //
//                         INPUT VIA BIOS                                 //
// ====================================================================== //

// Chama a interrupção da BIOS, para ler um caractere, espera até colocar o caractere
char get_char() {
    char c;
    __asm__ __volatile__ (
        "xor %%ah, %%ah\n\t"
        "int $0x16\n\t"
        "mov %%al, %0"
        : "=r"(c) :: "ax"
    );
    return c;
}

// Usa repetidamente get_char() até o usuário escrever enter
void get_string(char* buffer, int max) {
    int i = 0;
    while (i < max - 1) {
        char c = get_char();
        if (c == '\r') { // Enter
            putchar('\n');
            break;
        } else {
            putchar(c);
            buffer[i++] = c;
        }
    }
    buffer[i] = '\0';
}

// ====================================================================== //
//                         JOGO TERMO                                     //
// ====================================================================== //

#define TERMO "amigo"
#define MAX_INPUT 100

int comparar(const char *word, const char *wordle);

void digite(char *palavra) {
    char input[MAX_INPUT];

    printk("Digite uma palavra de 5 letras:\n");
    get_string(input, MAX_INPUT);

    // Transformar em minúsculo
    for (int i = 0; i < strlen(input); i++) {
        input[i] = tolower(input[i]);
    }

    if (strlen(input) != 5) {
        printk("A palavra deve ter 5 letras!\n\n");
        digite(palavra);
        return;
    }

    if (comparar(input, TERMO)) {
        strcpy(palavra, input);
        return;
    } else {
        printk("Tente novamente...\n\n");
        digite(palavra);
        return;
    }
}

int comparar(const char *word, const char *wordle) {
    int len = strlen(word);

    // Comparação do input com a palavra do termo
    if (strcmp(word, wordle) == 0) {
        printk("Parabéns! Você acertou: %s\n", word);
        return 1;
    }

    // Compara uma letra do input com todas do Termo
    for (int i = 0; i < len; i++) {
        int found = 0;
        for (int j = 0; j < len; j++) {
            if (word[i] == wordle[j]) {
                found = 1;
                if (i == j) {
                    printk("Letra %c está no lugar certo!\n", word[i]);
                } else {
                    printk("Letra %c existe, mas está no lugar errado.\n", word[i]);
                }
                break;
            }
        }
        if (!found) {
            printk("Letra %c não está na palavra.\n", word[i]);
        }
    }
    return 0;
}

// Roda o termo
int termo() {
    char palavra[20];
    digite(palavra);
    printk("Fim de jogo! A palavra final era: %s\n", palavra);
    return 0;
}

// ====================================================================== //
//                         KERNEL MAIN                                    //
// ====================================================================== //

// Função chamada pelo bootloader
void kernel_main() {
    printk("Kernel iniciado com sucesso!\n");
    termo();
}
