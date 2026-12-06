#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>


//Пример создание структуры
struct Developer {
    //Условно создатим собственную переменную сотрудника
    char name[20];
    //для него нужно имя (больше 20 символов имен нет [Имена Африки не в счет]
    //А так же не в счет имена шутки "Лоуренс Грегори Уоткинс" привет
    char password[100];
    //просто пароль
    char email[100];
    //"рабочая" почта
    char id[33];
    //создадим для айди функцию создания айди
};

struct point {
    int x;
    int y;
    struct point *next;
};

struct TakeTurns {
    char name[20];
    int turns;
};


char* IdCreator() {
    static char Id[32];
    char Symbols[26] = "1234567890abcdef!@#$%^&*-_";
    for (int i = 0; i < 32; i++) {
        int randomSymbol = rand() % 26;
        Id[i] = Symbols[randomSymbol];
    }
    Id[32] = '\0';                        // добавлено
    return Id;
}

int main(void) {
    srand((unsigned)time(NULL));

    struct Developer Sadsa ={"Sadsa","123456789", "test@gmail.comg"};
    strcpy(Sadsa.id, IdCreator());
    printf("%s\n", Sadsa.id);
    //Таким образам мы получаем "Sadsa" который имеент не стандартную переменную "Developer"
    //и в себе хранит его имя, пароль, почту и уникальный айди ( который по сути является использованием отдельной
    //реализованной функцией)
    struct Developer Sasha;
    //сейчас попробуем присвоить значение через "="
    //из-за того что в "Developer" одни массивы char для них
    //использование "=" невозможно -> создадим другую структуру
    //"очередь" будет иметь себе имя и номер ( условно номер в очереди)
    struct TakeTurns Sasha_turns;
    Sasha_turns.turns = 0;
    printf("%d", Sasha_turns.turns);
    //тем самы мы присвоили значение в структуре через "="

    //подводя итог по "струкутурам"
    //реализуем в области динамической мапяти
    struct Developer *David = NULL;
    David = (struct Developer*) malloc(sizeof(struct Developer));
    //из-за того что код на C а не на C++.
    //получаем: David = (struct Developer*) malloc(sizeof(struct Developer));
    //вместо желаемого: David = (Developer*) malloc(sizeof(Developer));
    strcpy(David->name, Sasha.id);

    printf("%s", David->name);
    stpcpy((*David).password, Sasha.password);
    printf("%s", David->password);
    free(David); // "Обязательно освобождаем память, как только она нам не нужна."
    //так же можем присвоить через точку, но для этого нужно (*David)
    //нужно разыменовыние

    //реализация динамической структуры типо списка
    struct point *head = NULL;// Переменная для хранения головы списка(или просто голова списка)
    // Далее создаём в памяти узел el_a
    struct point *el_a = (struct point*)malloc(sizeof( struct point));
    head = el_a; // Пусть el_a - будет головой.
    el_a->x = 1; // Инициализируем поля x,y,
    el_a->y = 2;
    el_a->next = NULL; // пока у элемента el_a соседнего элемента нет, поэтому ставим
    // Точно также, создадим еще два элемента в памяти, el_b, el_c и проинициализируем все поля.
    struct point *el_b = (struct point*)malloc(sizeof( struct point));
    el_b->x = 4;
    el_b->y = 5;
    el_b->next = NULL;
    struct point *el_c = (struct point*)malloc(sizeof( struct point));
    el_c->x = 3;
    el_c->y = 6;
    el_c->next = NULL;
    // К этому моменту, у нас в памяти созданы три элемета, но они ни как не связаны между собой.
    //Установим связи между элементами, следующим образом.
    el_a->next =el_b;
    el_b->next = el_c;
    struct point *ptrIx = NULL;//Объявили рабочую переменную
    ptrIx = head; // Устанавливаем ее на начала списка
    while (ptrIx){
        printf("point(%d,%d)", ptrIx->x, ptrIx->y);
        ptrIx = ptrIx->next;//Меняем значение переменной ptrIx,
        // присвоением значения поля next(адрес следующего элемента).
        // Теперь ptrIx смотрит на соседний элемент. Еще говорят так,
        // смещаем указатель ptrIx на соседний элемент.
        //Если поле next у хвоста принимает значение
        //(индикатор того, что дошли доконца), то цикл закончит свою работу,
        //иначе работа организована не верно

    }
}
