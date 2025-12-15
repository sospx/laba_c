#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    char data;
    struct Node* next;
    struct Node* prev;
} Node;

Node* head = NULL;
Node* tail = NULL;

void create_empty_list() {
    head = tail = NULL;
    printf("Список создан (пустой).\n");
}

void add_element() {
    char value;
    int pos;
    
    printf("Введите символ: ");
    scanf(" %c", &value);
    printf("Введите позицию (начиная с 1): ");
    scanf("%d", &pos);
    
    Node* new_node = (Node*)malloc(sizeof(Node));
    new_node->data = value;
    new_node->next = NULL;
    new_node->prev = NULL;
    
    if (head == NULL) {
        if (pos != 1) {
            printf("Ошибка: список пустой, можно добавить только на позицию 1\n");
            free(new_node);
            return;
        }
        head = tail = new_node;
        printf("Элемент добавлен.\n");
        return;
    }
    
    if (pos == 1) {
        new_node->next = head;
        head->prev = new_node;
        head = new_node;
        printf("Элемент добавлен.\n");
        return;
    }
    
    Node* current = head;
    int count = 1;
    
    while (current != NULL && count < pos - 1) {
        current = current->next;
        count++;
    }
    
    if (current == NULL) {
        printf("Ошибка: позиция слишком большая\n");
        free(new_node);
        return;
    }
    
    new_node->next = current->next;
    new_node->prev = current;
    
    if (current->next != NULL) {
        current->next->prev = new_node;
    } else {
        tail = new_node;
    }
    current->next = new_node;
    
    printf("Элемент добавлен.\n");
}

void print_element() {
    int pos;
    printf("Введите номер элемента: ");
    scanf("%d", &pos);
    
    if (head == NULL) {
        printf("Список пустой.\n");
        return;
    }
    
    Node* current = head;
    int count = 1;
    
    while (current != NULL && count < pos) {
        current = current->next;
        count++;
    }
    
    if (current == NULL) {
        printf("Ошибка: элемента с таким номером нет\n");
    } else {
        printf("Элемент %d: %c\n", pos, current->data);
    }
}

void delete_element() {
    int pos;
    printf("Введите номер элемента для удаления: ");
    scanf("%d", &pos);
    
    if (head == NULL) {
        printf("Список пустой.\n");
        return;
    }
    
    Node* current = head;
    int count = 1;
    
    while (current != NULL && count < pos) {
        current = current->next;
        count++;
    }
    
    if (current == NULL) {
        printf("Ошибка: элемента с таким номером нет\n");
        return;
    }
    
    if (current->prev != NULL) {
        current->prev->next = current->next;
    } else {
        head = current->next;
    }
    
    if (current->next != NULL) {
        current->next->prev = current->prev;
    } else {
        tail = current->prev;
    }
    
    free(current);
    printf("Элемент удален.\n");
}

void print_all() {
    if (head == NULL) {
        printf("Список пустой.\n");
        return;
    }
    
    printf("Список (с начала): ");
    Node* current = head;
    while (current != NULL) {
        printf("%c ", current->data);
        current = current->next;
    }
    printf("\n");
}

void remove_duplicates() {
    if (head == NULL) {
        printf("Список пустой.\n");
        return;
    }
    
    Node* current = head;
    int removed = 0;
    
    while (current != NULL) {
        Node* checker = current->next;
        
        while (checker != NULL) {
            if (checker->data == current->data) {
                Node* to_delete = checker;
                checker = checker->next;
                
                if (to_delete->prev != NULL) {
                    to_delete->prev->next = to_delete->next;
                }
                if (to_delete->next != NULL) {
                    to_delete->next->prev = to_delete->prev;
                }
                
                if (to_delete == tail) {
                    tail = to_delete->prev;
                }
                
                free(to_delete);
                removed++;
            } else {
                checker = checker->next;
            }
        }
        
        current = current->next;
    }
    
    if (removed > 0) {
        printf("Удалено %d дубликатов. Оставлены только уникальные элементы.\n", removed);
    } else {
        printf("Дубликатов не найдено.\n");
    }
}

void free_list() {
    Node* current = head;
    while (current != NULL) {
        Node* next = current->next;
        free(current);
        current = next;
    }
    head = tail = NULL;
}

int main() {
    int choice;
    create_empty_list();
    
    do {
        printf("\nДоступные действие:\n");
        printf("1. Создать пустой список\n");
        printf("2. Добавить элемент по номеру\n");
        printf("3. Печать элемента по номеру\n");
        printf("4. Удалить элемент по номеру\n");
        printf("5. Печать элемента по номеру (дубль)\n");
        printf("6. Печать всех элементов\n");
        printf("7. Удалить дубликаты\n");
        printf("0. Выход\n");
        printf("Выберите операцию: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 0:
                printf("Выход из программы.\n");
                break;
            case 1:
                free_list();
                create_empty_list();
                break;
            case 2:
                add_element();
                break;
            case 3:
                print_element();
                break;
            case 4:
                delete_element();
                break;
            case 5:
                print_element();
                break;
            case 6:
                print_all();
                break;
            case 7:
                remove_duplicates();
                break;
            default:
                printf("Неверный выбор!\n");
        }
    } while (choice != 0);
    free_list();
    return 0;
}