#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//Espaço para seis valores inteiros e espaço para 100 char(nome e e-mail)
#define BUFFER_SIZE (6 * sizeof(int) + 100 * sizeof(char))

#define INT_1 (*(int *)pBuffer)
#define INT_2 (*(int *)(pBuffer + sizeof(int)))
#define INT_3 (*(int *)(pBuffer + 2 * sizeof(int)))
#define INT_4 (*(int *)(pBuffer + 3 * sizeof(int)))
#define TOTAL_SIZE (*(int *)(pBuffer + 4 * sizeof(int)))
#define PEOPLE_SIZE (*(int *)(pBuffer + 5 * sizeof(int)))
#define PERSON_NAME ((char *)(pBuffer + 6 * sizeof(int)))
#define PERSON_EMAIL ((char *)(pBuffer + 6 * sizeof(int) + 50 * sizeof(char)))

void* add(void* pBuffer);
void* removePerson(void* pBuffer);
void searchPerson(void* pBuffer);
void listAll(void* pBuffer);


int main(){
    void* pBuffer = malloc(BUFFER_SIZE);
    if(!pBuffer){
        printf("Memória insuficiente");
        return 1;
    }

    memset(pBuffer, 0, BUFFER_SIZE);

    TOTAL_SIZE = BUFFER_SIZE;
    PEOPLE_SIZE = 0;
    
    while (1)
    {
        printf("1. Adicionar pessoa\n2. Remover pessoa\n3. Buscar pessoa\n4. Listar todos\n5. Sair\n");
        printf("Digite a opção: ");

        scanf("%d", &INT_1);

        switch (INT_1)
        {
        case 1:
            pBuffer = add(pBuffer);
            break;

        case 2:
            pBuffer = removePerson(pBuffer);
            break;

        case 3:
            searchPerson(pBuffer);
            break;

        case 4:
            listAll(pBuffer);
            break;

        case 5:
            free(pBuffer);
            exit(0);

        default:
            printf("Opção inválida!\n");
            break;
        }
    }

    return 0;
}


void* add(void* pBuffer){
    PEOPLE_SIZE++; 
    
    printf("Nome: ");
    scanf(" %[^\n]", PERSON_NAME);
    INT_1 = strlen(PERSON_NAME) + 1;

    printf("Idade: ");
    scanf("%d", &INT_2);

    printf("Email: ");
    scanf(" %[^\n]", PERSON_EMAIL);
    INT_3 = strlen(PERSON_EMAIL) + 1;

    pBuffer = realloc(pBuffer, TOTAL_SIZE + sizeof(int) + INT_1 + INT_3);

    memcpy(pBuffer + TOTAL_SIZE, PERSON_NAME, INT_1);
    memcpy(pBuffer + TOTAL_SIZE + INT_1, &INT_2, sizeof(int));
    memcpy(pBuffer + TOTAL_SIZE + INT_1 + sizeof(int), PERSON_EMAIL, INT_3);

    TOTAL_SIZE += sizeof(int) + INT_1 + INT_3;

    return pBuffer;
}


void* removePerson(void* pBuffer){
    searchPerson(pBuffer);

    printf("ID a remover: ");
    scanf("%d", &INT_1);

    if (INT_1 < 0 || INT_1 >= PEOPLE_SIZE){
        printf("ID inválido!\n");
        return pBuffer;
    }

    void* ptr = pBuffer + BUFFER_SIZE;
    INT_2 = 0;

    while (INT_2 < INT_1){
        ptr += strlen(ptr) + 1;
        ptr += sizeof(int);
        ptr += strlen(ptr) + 1;
        INT_2++;
    }

    void* start = ptr;

    INT_3 = strlen(ptr) + 1;
    ptr += INT_3;

    INT_3 += sizeof(int);
    INT_3 += strlen(ptr) + 1;

    memmove(start, start + INT_3, TOTAL_SIZE - ((start - pBuffer) + INT_3));

    PEOPLE_SIZE--;
    TOTAL_SIZE -= INT_3;

    return realloc(pBuffer, TOTAL_SIZE);
}


void searchPerson(void* pBuffer){
    printf("Nome: ");
    scanf(" %[^\n]", PERSON_NAME);

    void* ptr = pBuffer + BUFFER_SIZE;
    INT_1 = 0;
    INT_4 = 0;

    while (INT_1 < PEOPLE_SIZE){
        if (strstr(ptr, PERSON_NAME)){
            INT_4 = 1;
            printf("%d.\nNome: %s\n", INT_1, (char*)ptr);

            ptr += strlen(ptr) + 1;
            printf("Idade: %d\n", *(int*)ptr);

            ptr += sizeof(int);
            printf("Email: %s\n\n", (char*)ptr);

            ptr += strlen(ptr) + 1;
        } else {
            ptr += strlen(ptr) + 1;
            ptr += sizeof(int);
            ptr += strlen(ptr) + 1;
        }

        INT_1++;
    }
    if (INT_4 == 0){
        printf("Nenhuma pessoa encontrada com esse nome.");
    }
    
}


void listAll(void* pBuffer){
    if (PEOPLE_SIZE == 0){
        printf("Nenhuma pessoa cadastrada.\n");
        return;
    }

    void* ptr = pBuffer + BUFFER_SIZE;
    INT_1 = 0;

    while (INT_1 < PEOPLE_SIZE){
        printf("%d.\nNome: %s\n", INT_1, (char*)ptr);

        ptr += strlen(ptr) + 1;
        printf("Idade: %d\n", *(int*)ptr);

        ptr += sizeof(int);
        printf("Email: %s\n\n", (char*)ptr);

        ptr += strlen(ptr) + 1;

        INT_1++;
    }
}
