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




}
