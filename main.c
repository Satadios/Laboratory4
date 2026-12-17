#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct point {
    int x;
    int y;
    struct point *next;
};

struct Persona {
    char Surname[100];
    char Name[100];
    size_t age;
    size_t ID;
};

/* Какая из предложенных функций рабочая? Почему и где больше функционала?
   1 (void, *list)   - не рабочая: меняется только копия head, утечка памяти.
   2 (point*, *list) - рабочая только так: head = addToHead(head, x, y);
   3 (bool, **list)  - рабочая: меняет саму голову.
   4 (point*, **list)- рабочая, возможностей больше всего: меняет голову
                       и возвращает адрес нового узла (NULL при ошибке). */
struct point * addToHead(struct point **list, int x,int y)
{
    struct point *PtrIx = (struct point*) malloc(sizeof(struct point));
    if (PtrIx)
    {
        PtrIx->x = x;
        PtrIx->y = y;
        PtrIx->next = NULL;
        if (*list == NULL)
            *list = PtrIx;
        else
        {
            PtrIx->next = *list;
            *list = PtrIx;
        }
        return PtrIx;
    }
    return NULL;
}

struct point * addToTail(struct point **list, int x,int y)
{
    struct point *PtrIx = (struct point*) malloc(sizeof(struct point));
    if (PtrIx)
    {
        PtrIx->x = x;
        PtrIx->y = y;
        PtrIx->next = NULL;
        if (*list == NULL) //Если список пустой
            *list = PtrIx;
        else
        {
            //Устанавливаем указатель current на последний элемент.
            struct point *current = *list;
            for (; current->next; current = current->next);
            current->next = PtrIx;
        }
        return PtrIx;
    }
    return NULL;
}

// Функция добавление перед заданным
struct point * addBefore(struct point **list, int xx, int yy, int x, int y)
{
    if (*list == NULL)
        return NULL;
    if ((*list)->x == xx && (*list)->y == yy)
        return addToHead(list, x, y);

    struct point *current = *list;
    for (; current->next && (current->next->x != xx || current->next->y != yy);
           current = current->next);
    if (current->next == NULL)
        return NULL;

    struct point *PtrIx = (struct point*) malloc(sizeof(struct point));
    if (PtrIx)
    {
        PtrIx->x = x;
        PtrIx->y = y;
        PtrIx->next = current->next;
        current->next = PtrIx;
    }
    return PtrIx;
}

int main(void)
{
    struct point *head = NULL;
    addToTail(&head, 1, 1);
    addToTail(&head, 2, 2);
    addToTail(&head, 3, 3);

    /* Сначала проверяем current: если он NULL, правая часть && не вычисляется
       и не происходит обращения по пустому адресу. */
    int xx = 3, yy = 3;
    struct point *current = head;
    for (; current && (current->x != xx || current->y != yy);
         current = current->next);

    /* Вопрос 3
       Да, корректно: current->next == NULL, значит PtrIx->next станет NULL. */
    struct point *PtrIx = (struct point*) malloc(sizeof(struct point));
    if (current && PtrIx)
    {
        PtrIx->x = 4;
        PtrIx->y = 4;
        PtrIx->next = current->next;
        current->next = PtrIx;
    }

    addBefore(&head, 2, 2, 5, 5);

    for (struct point *ptrIx = head; ptrIx; ptrIx = ptrIx->next)
        printf("point(%d,%d)\n", ptrIx->x, ptrIx->y);

    // обращение к полю через оператор точка
    struct Persona prsA = {"Ivanov","Ivan", 34, 1109348};
    struct Persona *prsC = &prsA;
    printf("%s\n", (*prsC).Surname);
    return 0;
}