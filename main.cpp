/*
 * Визуализация сортировок — Qt 5.15
 * Односвязный список
 *
 * Наглядный сценарий:
 *   1. Индексы двигаются (зелёный = i, жёлтый = j)
 *   2. После перемещения — мигание (красные)
 *   3. Затем сравнение / обмен
 *   4. Индекс продолжает движение
 */

//
//Задание (формирование постановки задачи)
//создание приложение с визуальным интерфейсом
//постановка задачи описание  приложение визуализация сортировки ( сортировок)
//визуальный интерфейс(отдельная программа) и компоненты (выпадающий список{выбор сортировки},настроить набор данных {случ обрат },диапозон, генерация)
//(скорость отображение) управление процессом сортировки (пауза старт сброс)
//исохдные данные генерируем -> проприцируем в виде стобиков [исходное отображение данных]
//-> процесс сортировки отобразить,(несколько индексов: зеленый-где  находится сейчас внешний индекс, желтый - бежит ищет на интерации, красными - сравниваниеф(при обемене))
//(количество элементов  постоянно/различно)
//множество данных реализуем через списки  ( и через механизм событий)
//(событийное управление) и внеденрение уже реализованных алгоритмов (своих ,скажут) <- на что акцент
//
//оператор new
//
//про события (НУЖНО ОБРАБОТАТЬ СОБЫТИЯ!)
//connect ( указатель на обьект, событие этого обьекта:сигнал/событие, указатель на обьект, связывание с функцией)
//все будут с таймером
//

#include <QApplication>
#include <QWidget>
#include <QTimer>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QComboBox>
#include <QSpinBox>
#include <QSlider>
#include <QPainter>
#include <QPaintEvent>
#include <QRandomGenerator>
#include <algorithm>
#include <vector>


// ============================================================
struct Node {
    int   value;
    Node* next;
};

// Фазы визуализации одного шага
enum VisPhase {
    PhaseMove,      // индекс(ы) только что переместились
    PhaseBlink,     // мигаем сравниваемые элементы
    PhaseAction     // выполняем сравнение / обмен
};

// ============================================================

//Структура которя описывает текущее состояние шага. Посмотрите на параметры. Можно модифицировать
struct State {
    Node* head;
    int   size;
    int   maxValue;

    int   algo;                 // 0 Bubble, 1 Your Method

    int   genMin;
    int   genMax;
    int   arrayType;

    // Индексы алгоритма
    int   pass;
    Node* iNode;                // внешний индекс  → ЗЕЛЁНЫЙ
    Node* jNode;                // внутренний индекс → ЖЁЛТЫЙ
    Node* minNode;              // для Selection
    int   key;
    bool  innerStarted;

    // Подсветка сравнения
    Node* comparing1;
    Node* comparing2;

    // Управление фазами
    VisPhase phase;
    int      blinkLeft;         // сколько тиков мигания осталось

    int   comparisons;
    int   swaps;

    bool  running;
    bool  finished;
    int   speedMs;
};


//Состояние объявляем глобальным
State g;

// ============================================================
//                     Для списка
// ============================================================

Node* createNode(int value)
{
    Node* n = new Node;
    n->value = value;
    n->next  = nullptr;
    return n;
}

// Подумайте, почему тут двойной указатель. Напришите ответ в комментариях кода

// При Node* получаем копию head , и менять могли только хвосты
// Node** = &Node
void clearList(Node** head)
{
    Node* cur = *head;
    while (cur) {
        Node* next = cur->next;
        free(cur);
        cur = next;
    }
    *head = NULL;
}

//Создание списка из массива
void buildListFromArray(Node** head, int *mas, int size)
{
    *head = NULL;
    Node* tail = NULL;

    for (int i = 0; i < size; i++) {
        Node* n = (Node*)malloc(sizeof(Node));
        if (!n) return;

        n->value = mas[i];
        n->next = NULL;

        if (*head == NULL) {
            *head = n;
            tail = n;
        } else {
            tail->next = n;
            tail = n;
        }
    }
}


int findMax(Node* head)
{
    if (!head) return 1;
    int m = head->value;
    for (Node* p = head->next; p; p = p->next)
        if (p->value > m) m = p->value;
    return m;
}

// ============================================================
//                     Генерация данных. Тут используем вашу функцию по генерации данных
// ============================================================

int *createArray(int size,int minVal,int maxVal,int type) {
    if (minVal > maxVal) { return NULL; }
    int *array = (int *)malloc(size * sizeof(int));

    if (array == NULL) { return NULL; }

    long long range = (long long)maxVal - minVal + 1;

    for (int i = 0; i < size; i++) {
        if (type == 0) {
            array[i] = rand() % range + minVal;
        } else {
            long long begin = minVal + range * (long long)i/(long long)size;
            long long end = minVal + range * (long long)(i+1)/(long long)size;

            if (end < begin) {end = begin;}

            int a = (int)(begin +rand() % (end - begin + 1));
            int k = 4;
            if (k > range) k = (int)range;
            long long step = range / k;

            if (type == 3) {
                int j = rand() % k;
                array[i] = (int)(minVal + step * j);
            } else if (type == 2) {
                array[i] = a;
            } else if (type == 1) {
                array[size - 1 - i] = a;
            }
        }
    }
    if (type == 2) {
        for (int j = 0; j < 3; j++) {
            int randNumber = rand() % size;
            array[randNumber] = rand() % range + minVal;;
        }
    }
    return array;
}


//!!!!Нужно сгенерировать данные , что бы увидеть результат!!!
void generateNewData()
{
    //Тут задается общее количество переменных. и генерируются данные
    const int SIZE = 16;
    int *arr = createArray(SIZE, g.genMin, g.genMax, g.arrayType);
    buildListFromArray(&g.head, arr, SIZE);
    //Инициализация состояния g
    g.size     = SIZE;
    g.maxValue = findMax(g.head);
    if (g.maxValue < 1) g.maxValue = 1;
}

// ============================================================
void resetAlgorithmState()
{
    g.pass         = 0;
    g.iNode        = g.head;
    g.jNode        = nullptr;
    g.minNode      = nullptr;
    g.key          = 0;
    g.innerStarted = false;

    g.comparing1   = nullptr;
    g.comparing2   = nullptr;

    g.phase        = PhaseMove;
    g.blinkLeft    = 0;

    g.comparisons  = 0;
    g.swaps        = 0;

    g.running      = false;
    g.finished     = false;
}

// ============================================================
//          ПОШАГОВЫЕ АЛГОРИТМЫ С ФАЗАМИ ВИЗУАЛИЗАЦИИ
//
//  Типичный цикл одного сравнения:
//    PhaseMove  → показали, куда переехали индексы (зелёный/жёлтый)
//    PhaseBlink → мигаем пару красным
//    PhaseAction→ делаем сравнение/обмен и готовим следующий ход
// ============================================================

void startBlink(Node* a, Node* b)
{
    g.comparing1 = a;
    g.comparing2 = b;
    g.blinkLeft  = 5;          // количество переключений
    g.phase      = PhaseBlink;
}

// -------------------- Bubble --------------------
bool stepBubble()
{
    if (!g.head || g.size < 2) return true;

    // --- PhaseMove: двигаем j ---
    if (g.phase == PhaseMove) {
        if (!g.innerStarted) {
            g.jNode = g.head;
            g.innerStarted = true;
            // показали начальное положение j
            return false;
        }

        if (g.jNode && g.jNode->next) {
            // Готовимся сравнивать текущую пару → запускаем мигание
            startBlink(g.jNode, g.jNode->next);
            return false;
        }

        // Конец прохода
        g.pass++;
        g.innerStarted = false;
        g.jNode = nullptr;
        g.comparing1 = g.comparing2 = nullptr;

        if (g.pass >= g.size - 1)
            return true;

        g.phase = PhaseMove;
        return false;
    }

    // --- PhaseBlink обрабатывается в onTimer (просто мигаем) ---

    // --- PhaseAction: реальное сравнение ---
    if (g.phase == PhaseAction) {
        g.comparing1 = g.jNode;
        g.comparing2 = g.jNode->next;
        g.comparisons++;

        if (g.jNode->value > g.jNode->next->value) {
            std::swap(g.jNode->value, g.jNode->next->value);
            g.swaps++;
        }

        // Сдвигаем j дальше
        g.jNode = g.jNode->next;
        g.comparing1 = g.comparing2 = nullptr;
        g.phase = PhaseMove;       // следующий тик покажет новое положение j
        return false;
    }

    return false;
}

// -------------------- Ваша сортировка -----------------
bool selectionSort()
{
    if (!g.head || g.size < 2) return true;

    int count = g.size - g.pass;               // длина неотсортированной части
    if (count < 2) return true;

    if (g.phase == PhaseMove) {
        if (!g.innerStarted) {                 // начало прохода
            g.iNode = g.head;
            for (int k = 0; k < count - 1; k++)
                g.iNode = g.iNode->next;
            g.minNode = g.head;
            g.jNode   = g.head->next;
            g.innerStarted = true;
            return false;
        }
        if (g.jNode) {                         // сканируем дальше
            g.key = 0;
            startBlink(g.jNode, g.minNode);
            return false;
        }
        if (g.minNode != g.iNode) {            // нужен обмен
            g.key = 1;
            startBlink(g.minNode, g.iNode);
            return false;
        }
        // максимум уже на месте -> конец прохода (код ниже)
    }
    else if (g.phase == PhaseAction) {
        if (g.key == 0) {                      // сравнение
            g.comparisons++;
            if (g.jNode->value > g.minNode->value)
                g.minNode = g.jNode;
            g.jNode = (g.jNode == g.iNode) ? nullptr : g.jNode->next;
            g.comparing1 = g.comparing2 = nullptr;
            g.phase = PhaseMove;
            return false;
        }
        std::swap(g.minNode->value, g.iNode->value);   // обмен
        g.swaps++;
        // дальше - конец прохода
    }
    else {
        return false;                          // PhaseBlink обрабатывает onTimer
    }

    // ---- конец прохода ----
    g.pass++;
    g.innerStarted = false;
    g.jNode = g.minNode = nullptr;
    g.comparing1 = g.comparing2 = nullptr;
    g.phase = PhaseMove;
    return (g.size - g.pass) < 2;              // true = отсортировано
}
// -------------------- Insertion --------------------

//Убрал!

// ============================================================
//                   Рисуем bars. Эту функцию смотрим внимательно
// ============================================================

void drawBars(QPainter &p, int w, int h)
{
    p.fillRect(0, 0, w, h, QColor(24, 24, 30));

    if (!g.head || g.size == 0) return;

    int gap = 3;
    int barW = (w - 24) / g.size - gap;
    if (barW < 6) barW = 6;

    int maxH = h - 52;
    int x = 12;

    bool blinkOn = (g.blinkLeft % 2 == 1);

    for (Node* node = g.head; node; node = node->next) {
        int barH = (node->value * maxH) / g.maxValue;
        if (barH < 4) barH = 4;
        int y = h - barH - 32;

        QColor color(55, 140, 210);   // обычный

        // Жёлтый — внутренний индекс j
        if (node == g.jNode)
            color = QColor(240, 190, 40);

        // Зелёный — внешний индекс i (приоритет выше)
        if (node == g.iNode)
            color = QColor(45, 185, 85);

        // Красный — сравнение / мигание (самый высокий приоритет)
        if (node == g.comparing1 || node == g.comparing2) {
            if (g.phase == PhaseBlink && g.blinkLeft > 0)
                color = blinkOn ? QColor(255, 65, 65) : QColor(90, 30, 30);
            else
                color = QColor(230, 60, 60);
        }

        p.setBrush(color);
        p.setPen(Qt::NoPen);
        p.drawRoundedRect(x, y, barW, barH, 4, 4);

        // значение
        p.setPen(QColor(220, 220, 220));
        p.setFont(QFont("Segoe UI", 9));
        p.drawText(x - 1, h - 24, barW + 2, 18,
                   Qt::AlignHCenter | Qt::AlignTop,
                   QString::number(node->value));

        x += barW + gap;
    }

    // Легенда
    p.setPen(QColor(160, 160, 160));
    p.setFont(QFont("Segoe UI", 10));
    p.drawText(12, 18, "Зелёный = i (внешний)    Жёлтый = j (внутренний)    Красный + мигание = сравнение");
}

// ============================================================
//                    Здесь виджеты. Нужны нам для организации визуального интерфейса. Это Классы.
// ============================================================

class Canvas : public QWidget
{
    Q_OBJECT
public:
    explicit Canvas(QWidget *parent = nullptr) : QWidget(parent) {
        setMinimumHeight(330);
        setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    }
protected:
    void paintEvent(QPaintEvent *) override {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing, true);
        drawBars(p, width(), height());
    }
};

class MainWindow : public QWidget
{
    Q_OBJECT
public:
    //Создаем окно
    MainWindow(QWidget *parent = nullptr) : QWidget(parent)
    {
        setWindowTitle("Визуализация сортировок — наглядные индексы (Qt 5.15)");
        resize(960, 660);

        comboAlgo = new QComboBox;
        comboAlgo->addItem("Bubble Sort");
        comboAlgo->addItem("Insertion Sort");



        comboType = new QComboBox;
        comboType->addItem("Случайный");
        comboType->addItem("Обратный порядок");
        comboType->addItem("Почти отсортированный");
        comboType->addItem("Мало уникальных");

        spinMin = new QSpinBox;
        spinMin->setRange(1, 999);
        spinMin->setValue(5);
        spinMin->setPrefix("от ");

        spinMax = new QSpinBox;
        spinMax->setRange(1, 999);
        spinMax->setValue(99);
        spinMax->setPrefix("до ");

        btnGenerate = new QPushButton("Сгенерировать");

        sliderSpeed = new QSlider(Qt::Horizontal);
        sliderSpeed->setRange(50, 800);
        sliderSpeed->setValue(220);
        sliderSpeed->setMinimumWidth(150);
        lblSpeed = new QLabel("220 мс");

        btnStart = new QPushButton("Старт");
        btnPause = new QPushButton("Пауза");
        btnReset = new QPushButton("Сброс");

        statsLabel = new QLabel;
        statsLabel->setStyleSheet("font-size: 14px; color: #e0e0e0; padding: 4px;");

        canvas = new Canvas;

        QHBoxLayout *row1 = new QHBoxLayout;
        row1->addWidget(new QLabel("Алгоритм:"));
        row1->addWidget(comboAlgo);
        row1->addSpacing(12);
        row1->addWidget(new QLabel("Тип:"));
        row1->addWidget(comboType);
        row1->addSpacing(8);
        row1->addWidget(spinMin);
        row1->addWidget(spinMax);
        row1->addWidget(btnGenerate);
        row1->addStretch();

        QHBoxLayout *row2 = new QHBoxLayout;
        row2->addWidget(new QLabel("Скорость:"));
        row2->addWidget(sliderSpeed);
        row2->addWidget(lblSpeed);
        row2->addSpacing(20);
        row2->addWidget(btnStart);
        row2->addWidget(btnPause);
        row2->addWidget(btnReset);
        row2->addStretch();

        QVBoxLayout *mainLay = new QVBoxLayout(this);
        mainLay->addLayout(row1);
        mainLay->addLayout(row2);
        mainLay->addWidget(statsLabel);
        mainLay->addWidget(canvas, 1);

        timer = new QTimer(this);

        connect(timer, &QTimer::timeout, this, &MainWindow::onTimer);

        connect(btnStart,    &QPushButton::clicked, this, &MainWindow::onStart);
        connect(btnPause,    &QPushButton::clicked, this, &MainWindow::onPause);
        connect(btnReset,    &QPushButton::clicked, this, &MainWindow::onReset);
        connect(btnGenerate, &QPushButton::clicked, this, &MainWindow::onGenerate);
        connect(comboAlgo,   QOverload<int>::of(&QComboBox::currentIndexChanged),
                this, &MainWindow::onAlgoChanged);
        connect(sliderSpeed, &QSlider::valueChanged, this, &MainWindow::onSpeedChanged);

        g.head = nullptr;
        g.genMin = 5;
        g.genMax = 99;
        g.arrayType = 0;
        g.speedMs = 220;
        g.algo = 0;

        generateNewData();
        resetAlgorithmState();
        updateStats();
        canvas->update();
    }

    ~MainWindow() { clearList(&(g.head)); }

private slots:
    void onTimer()
    {
        if (!g.running || g.finished) return;

        // ----- Фаза мигания -----
        if (g.phase == PhaseBlink) {
            if (g.blinkLeft > 0) {
                g.blinkLeft--;
                canvas->update();
                return;
            }
            // Мигание закончилось → переходим к действию
            g.phase = PhaseAction;
            // сразу выполняем действие в этом же тике
        }

        // ----- Движение индексов или действие -----
        bool done = false;

        // Разберитесь, как работает оператор switch!!!!!!!

        switch (g.algo) {
            case 0: done = stepBubble();     break;
            case 1: done = selectionSort(); break;

        }

        updateStats();
        canvas->update();

        if (done) {
            g.finished = true;
            g.running  = false;
            timer->stop();
            btnStart->setText("Старт");
            statsLabel->setText(statsLabel->text() + "   Готово");
        }
    }

    void onStart()
    {
        if (g.finished) {
            resetAlgorithmState();
            canvas->update();
        }
        g.running  = true;
        g.finished = false;
        timer->start(g.speedMs);
        btnStart->setText("Идёт...");
    }

    void onPause()
    {
        if (!g.running) return;
        g.running = false;
        timer->stop();
        btnStart->setText("Старт");
    }

    void onReset()
    {
        timer->stop();
        generateNewData();
        resetAlgorithmState();
        updateStats();
        canvas->update();
        btnStart->setText("Старт");
    }

    void onGenerate()
    {
        timer->stop();
        g.genMin    = spinMin->value();
        g.genMax    = spinMax->value();
        g.arrayType = comboType->currentIndex();
        generateNewData();
        resetAlgorithmState();
        updateStats();
        canvas->update();
        btnStart->setText("Старт");
    }

    void onAlgoChanged(int index)
    {
        g.algo = index;
        onReset();
    }

    void onSpeedChanged(int value)
    {
        g.speedMs = value;
        lblSpeed->setText(QString("%1 мс").arg(value));
        if (g.running)
            timer->setInterval(value);
    }

private:
    //Обновление статуса
    void updateStats()
    {
        // что здесь объявляем????
        const char* names[] = {"Bubble","Insert"};

        statsLabel->setText(
            QString("[%1]   Сравнений: %2    Обменов: %3    Элементов: %4")
                .arg(names[g.algo])
                .arg(g.comparisons)
                .arg(g.swaps)
                .arg(g.size));
    }

    //Объявляем указатели на виджеты
    QComboBox   *comboAlgo;
    QComboBox   *comboType;
    QSpinBox    *spinMin;
    QSpinBox    *spinMax;
    QPushButton *btnGenerate;
    QSlider     *sliderSpeed;
    QLabel      *lblSpeed;
    QPushButton *btnStart;
    QPushButton *btnPause;
    QPushButton *btnReset;
    QLabel      *statsLabel;
    Canvas      *canvas;
    QTimer      *timer;
};

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setStyle("Fusion");

    MainWindow w;
    w.show();

    return app.exec();
}

#include "main.moc"